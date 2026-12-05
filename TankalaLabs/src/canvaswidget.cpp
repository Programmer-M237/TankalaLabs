// canvaswidget.cpp
#include "canvaswidget.h"
#include "floatingtable.h"
#include "labtheme.h"
#include <QPainter>
#include <QPaintEvent>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QResizeEvent>
#include <QShowEvent>
#include <QTimer>
#include <QtMath>

#include <limits>

namespace {

constexpr int kCanvasEdgeMargin = 160;
constexpr int kCanvasGrowth = 2400;
constexpr int kGridPeriod = 120;
constexpr int kMaxLogicalCanvasDimension = std::numeric_limits<int>::max() / 3;

int growthToGridMultiple(int amount)
{
    return qMax(kCanvasGrowth,
                ((amount + kGridPeriod - 1) / kGridPeriod) * kGridPeriod);
}

} // namespace

// --- ScrollArea with Pan + Zoom ---
CanvasScrollArea::CanvasScrollArea(QWidget *parent) : QScrollArea(parent) {
    setWidgetResizable(false);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setFrameShape(QFrame::NoFrame);
    // Slim scroll bars (these also apply to the tables inside the canvas)
    setStyleSheet(QString("CanvasScrollArea { background: %1; }").arg(LabTheme::paper.name())
                  + LabTheme::scrollBarStyle());
    connect(horizontalScrollBar(), &QScrollBar::valueChanged,
            this, [this] { ensureCanvasMargins(); });
    connect(verticalScrollBar(), &QScrollBar::valueChanged,
            this, [this] { ensureCanvasMargins(); });
}

CanvasWidget* CanvasScrollArea::canvas() const {
    return qobject_cast<CanvasWidget*>(widget());
}

void CanvasScrollArea::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
    QTimer::singleShot(0, this, [this] { ensureCanvasMargins(); });
}

void CanvasScrollArea::showEvent(QShowEvent *event)
{
    QScrollArea::showEvent(event);
    QTimer::singleShot(0, this, [this] { ensureCanvasMargins(); });
}

void CanvasScrollArea::ensureCanvasMargins()
{
    if (m_extendingCanvas)
        return;

    CanvasWidget *canvasWidget = canvas();
    if (!canvasWidget || viewport()->width() <= 0 || viewport()->height() <= 0)
        return;

    QScrollBar *horizontal = horizontalScrollBar();
    QScrollBar *vertical = verticalScrollBar();
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;

    auto expandAxis = [this](QScrollBar *bar, int viewportLength, int canvasLength,
                             int &before, int &after) {
        const int range = bar->maximum();
        if (range <= 2 * kCanvasEdgeMargin) {
            const int needed = qCeil((viewportLength + 2.0 * kCanvasEdgeMargin) /
                                     canvas()->zoom()) - canvasLength;
            after = growthToGridMultiple(qMax(1, needed));
            return;
        }

        if (bar->value() <= kCanvasEdgeMargin)
            before = kCanvasGrowth;
        if (range - bar->value() <= kCanvasEdgeMargin)
            after = kCanvasGrowth;
    };

    expandAxis(horizontal, viewport()->width(), canvasWidget->baseCanvasSize().width(),
               left, right);
    expandAxis(vertical, viewport()->height(), canvasWidget->baseCanvasSize().height(),
               top, bottom);

    if (left == 0 && top == 0 && right == 0 && bottom == 0)
        return;

    const int oldHorizontal = horizontal->value();
    const int oldVertical = vertical->value();
    const double zoom = canvasWidget->zoom();
    const QSize oldCanvasSize = canvasWidget->baseCanvasSize();
    m_extendingCanvas = true;
    canvasWidget->extendCanvas(left, top, right, bottom);
    horizontal->setValue(oldHorizontal + qRound(left * zoom));
    vertical->setValue(oldVertical + qRound(top * zoom));
    m_extendingCanvas = false;

    if (canvasWidget->baseCanvasSize() != oldCanvasSize)
        QTimer::singleShot(0, this, [this] { ensureCanvasMargins(); });
}

void CanvasScrollArea::wheelEvent(QWheelEvent *e) {
    // Ctrl + Wheel = Zoom, Normal Wheel = Scroll
    if (e->modifiers() & Qt::ControlModifier) {
        if (e->angleDelta().y() > 0) canvas()->zoomIn();
        else canvas()->zoomOut();
        e->accept();
        return;
    }
    QScrollArea::wheelEvent(e);
}

void CanvasScrollArea::mousePressEvent(QMouseEvent *e) {
    // Middle button OR Space + Left = Pan
    if (e->button() == Qt::MiddleButton || (e->button() == Qt::LeftButton && (e->modifiers() & Qt::ShiftModifier))) {
        m_panning = true;
        m_lastPanPoint = e->pos();
        setCursor(Qt::ClosedHandCursor);
        e->accept();
        return;
    }
    QScrollArea::mousePressEvent(e);
}

void CanvasScrollArea::mouseMoveEvent(QMouseEvent *e) {
    if (m_panning) {
        QPoint delta = e->pos() - m_lastPanPoint;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        m_lastPanPoint = e->pos();
        e->accept();
        return;
    }
    QScrollArea::mouseMoveEvent(e);
}

void CanvasScrollArea::mouseReleaseEvent(QMouseEvent *e) {
    if (m_panning) {
        m_panning = false;
        setCursor(Qt::ArrowCursor);
        e->accept();
        return;
    }
    QScrollArea::mouseReleaseEvent(e);
}

// --- Canvas ---
CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    setMinimumSize(m_baseCanvasSize);
    setAttribute(Qt::WA_OpaquePaintEvent);   // paintEvent fills every pixel itself
}

// Graph paper: a square every 24px at 100% zoom, a heavier line every 5th square
void CanvasWidget::paintEvent(QPaintEvent *e) {
    QPainter p(this);
    const QRect r = e->rect();
    p.fillRect(r, LabTheme::paper);

    auto drawGrid = [&](double step, const QColor &color) {
        p.setPen(QPen(color, 0));   // width 0 = always one device pixel
        for (int i = int(r.left() / step); i * step <= r.right() + step; ++i) {
            const int x = qRound(i * step);
            p.drawLine(x, r.top(), x, r.bottom());
        }
        for (int j = int(r.top() / step); j * step <= r.bottom() + step; ++j) {
            const int y = qRound(j * step);
            p.drawLine(r.left(), y, r.right(), y);
        }
    };

    const double minor = LabTheme::gridStep * m_zoom;
    if (minor >= 7.0)   // at small zoom the fine grid turns to noise, so keep only the heavy lines
        drawGrid(minor, LabTheme::gridMinor);
    drawGrid(minor * LabTheme::gridMajorEvery, LabTheme::gridMajor);
}

FloatingTable* CanvasWidget::addEntity(const QString &name, QPoint pos) {
    return addEntity(name, nullptr, pos);
}

FloatingTable* CanvasWidget::addEntity(const QString &name, QAbstractItemModel *model, QPoint pos) {
    auto *t = new FloatingTable(name, model, this);
    QRect r(pos, QSize(320, 240));
    t->setBaseGeometry(r);
    t->applyZoom(m_zoom);   // a new window must respect the current zoom
    t->show();

    wireEntity(t);
    return t;
}

void CanvasWidget::wireEntity(FloatingTable *t) {
    connect(t, &FloatingTable::closed, this, [this, t]{ removeEntity(t); });
    connect(t, &FloatingTable::hiddenRequested, this, [this, t]{ hideEntity(t); });
    connect(t, &FloatingTable::maximizeRequested, this, [this, t]{ emit entityMaximizeRequested(t); });
}

FloatingTable* CanvasWidget::addEntityFromFile(const QString &filePath) {
    // Example: "C:/data/binary.txt" -> Entity name = "binary"
    QString name = QFileInfo(filePath).baseName();
    auto *t = addEntity(name, QPoint(100, 100));
    // Here you would parse filePath and fill t->tableView() model
    // QFile f(filePath); f.open(...); ...
    return t;
}

void CanvasWidget::removeEntity(FloatingTable *t) {
    emit entityRemoved(t);
    m_hidden.removeOne(t);
    t->deleteLater();
}

void CanvasWidget::hideEntity(FloatingTable *t) {
    t->hide();
    if (!m_hidden.contains(t)) m_hidden.append(t);
}

void CanvasWidget::showAllHidden() {
    for (auto *t : m_hidden) t->show();
    m_hidden.clear();
}

void CanvasWidget::setZoom(double zoom) {
    m_zoom = qBound(0.25, zoom, 3.0); // 25% to 300%
    setFixedSize(int(m_baseCanvasSize.width() * m_zoom),
                 int(m_baseCanvasSize.height() * m_zoom));
    for (auto *child : findChildren<FloatingTable*>()) {
        child->applyZoom(m_zoom);
    }
}

void CanvasWidget::extendCanvas(int left, int top, int right, int bottom)
{
    auto fitExtensions = [](int current, int &before, int &after) {
        int remaining = qMax(0, kMaxLogicalCanvasDimension - current);
        before = qMin(before, remaining);
        remaining -= before;
        after = qMin(after, remaining);
    };
    fitExtensions(m_baseCanvasSize.width(), left, right);
    fitExtensions(m_baseCanvasSize.height(), top, bottom);
    if (left == 0 && top == 0 && right == 0 && bottom == 0)
        return;

    m_baseCanvasSize.rwidth() += left + right;
    m_baseCanvasSize.rheight() += top + bottom;
    for (FloatingTable *child : findChildren<FloatingTable*>()) {
        QRect geometry = child->baseGeometry();
        geometry.translate(left, top);
        child->setBaseGeometry(geometry);
        child->applyZoom(m_zoom);
    }

    setFixedSize(int(m_baseCanvasSize.width() * m_zoom),
                 int(m_baseCanvasSize.height() * m_zoom));
}

void CanvasWidget::zoomIn() { setZoom(m_zoom + 0.1); }
void CanvasWidget::zoomOut() { setZoom(m_zoom - 0.1); }
void CanvasWidget::resetZoom() { setZoom(1.0); }

bool CanvasWidget::saveToTextFile(const QString &filePath) {
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&f);
    out << "ZOOM:" << m_zoom << "\n";
    for (auto *t : findChildren<FloatingTable*>()) {
        if (t->isVisible()) out << t->toTextLine() << "\n";
    }
    return true;
}

bool CanvasWidget::loadFromTextFile(const QString &filePath) {
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    // Clear existing
    for (auto *t : findChildren<FloatingTable*>()) {
        emit entityRemoved(t);
        t->deleteLater();
    }

    QTextStream in(&f);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.startsWith("ZOOM:")) {
            setZoom(line.mid(5).toDouble());
            continue;
        }
        if (line.isEmpty()) continue;
        auto *t = FloatingTable::fromTextLine(line, this);
        if (t) {
            wireEntity(t);
            t->show();
            t->applyZoom(m_zoom);
        }
    }
    return true;
}
