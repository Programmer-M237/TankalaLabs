// floatingtable.cpp
#include "floatingtable.h"
#include "generatortablemodel.h"
#include "labtheme.h"

#include <QAbstractButton>
#include <QAbstractItemModel>
#include <QApplication>
#include <QFontMetrics>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QPushButton>
#include <QToolButton>
#include <QHeaderView>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QTableView>
#include <QVBoxLayout>
#include <functional>

namespace {

// The smallest and largest a window can be resized to, at 100% zoom
const QSize kMinBaseSize(220, 140);
const int   kMaxBaseSide = 1800;

class DotColumnDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

protected:
    void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override
    {
        QStyledItemDelegate::initStyleOption(option, index);
        option->font.setPointSizeF(qMax(28.0, option->font.pointSizeF() * 2.5));
    }
};

// Title bar button drawn with QPainter, so no icon files are needed
class TitleButton : public QAbstractButton {
public:
    enum Kind { Collapse, Expand, Maximize, Hide, Close };

    TitleButton(Kind kind, const QString &tip, QWidget *parent)
        : QAbstractButton(parent), m_kind(kind)
    {
        setFixedSize(24, 24);
        setFocusPolicy(Qt::NoFocus);
        setAttribute(Qt::WA_Hover);
        setToolTip(tip);
    }

    void setKind(Kind kind, const QString &tip) {
        m_kind = kind;
        setToolTip(tip);
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        if (underMouse() || isDown()) {
            const QColor fill = (m_kind == Close) ? LabTheme::penRed
                                                  : QColor(255, 255, 255, isDown() ? 64 : 40);
            p.setPen(Qt::NoPen);
            p.setBrush(fill);
            p.drawRoundedRect(QRectF(rect()).adjusted(1, 1, -1, -1), 5, 5);
        }

        p.setPen(QPen(LabTheme::inkText, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        const QPointF c = QRectF(rect()).center();

        switch (m_kind) {
        case Collapse: {            // chevron pointing up
            QPolygonF v;
            v << QPointF(c.x() - 4, c.y() + 2) << QPointF(c.x(), c.y() - 2) << QPointF(c.x() + 4, c.y() + 2);
            p.drawPolyline(v);
            break;
        }
        case Expand: {              // chevron pointing down
            QPolygonF v;
            v << QPointF(c.x() - 4, c.y() - 2) << QPointF(c.x(), c.y() + 2) << QPointF(c.x() + 4, c.y() - 2);
            p.drawPolyline(v);
            break;
        }
        case Maximize:              // the usual window-maximize square
            p.drawRoundedRect(QRectF(c.x() - 4, c.y() - 4, 8, 8), 1.5, 1.5);
            break;
        case Hide: {                // eye with a slash
            QPainterPath eye;
            eye.moveTo(c.x() - 6, c.y());
            eye.quadTo(c.x(), c.y() - 6.5, c.x() + 6, c.y());
            eye.quadTo(c.x(), c.y() + 6.5, c.x() - 6, c.y());
            p.drawPath(eye);
            p.drawEllipse(c, 1.7, 1.7);
            p.drawLine(QPointF(c.x() - 5, c.y() + 5), QPointF(c.x() + 5, c.y() - 5));
            break;
        }
        case Close:
            p.drawLine(QPointF(c.x() - 3.8, c.y() - 3.8), QPointF(c.x() + 3.8, c.y() + 3.8));
            p.drawLine(QPointF(c.x() - 3.8, c.y() + 3.8), QPointF(c.x() + 3.8, c.y() - 3.8));
            break;
        }
    }

private:
    Kind m_kind;
};

// Ink-coloured title bar: entity name on the left, buttons on the right
class TitleBar : public QWidget {
public:
    TitleBar(const QString &text, QWidget *parent) : QWidget(parent), m_text(text) {
        setFixedHeight(LabTheme::titleHeight);
        auto *row = new QHBoxLayout(this);
        row->setContentsMargins(12, 0, 5, 0);
        row->setSpacing(1);
        row->addStretch();
        collapseBtn = new TitleButton(TitleButton::Collapse, "Collapse", this);
        maximizeBtn = new TitleButton(TitleButton::Maximize, "Open in a tab", this);
        hideBtn     = new TitleButton(TitleButton::Hide, "Hide", this);
        closeBtn    = new TitleButton(TitleButton::Close, "Close", this);
        row->addWidget(collapseBtn);
        row->addWidget(maximizeBtn);
        row->addWidget(hideBtn);
        row->addWidget(closeBtn);
    }

    // When collapsed the bar is the whole window, so it needs rounded bottom corners too
    void setCollapsed(bool collapsed) {
        m_collapsed = collapsed;
        collapseBtn->setKind(collapsed ? TitleButton::Expand : TitleButton::Collapse,
                             collapsed ? "Expand" : "Collapse");
        update();
    }

    TitleButton *collapseBtn = nullptr;
    TitleButton *maximizeBtn = nullptr;
    TitleButton *hideBtn = nullptr;
    TitleButton *closeBtn = nullptr;

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        const QRectF b = rect();
        const qreal r = LabTheme::cardRadius - 1;   // sits 1px inside the card border
        QPainterPath bar;
        if (m_collapsed) {
            bar.addRoundedRect(b, r, r);
        } else {
            bar.moveTo(b.left(), b.bottom());
            bar.lineTo(b.left(), b.top() + r);
            bar.arcTo(b.left(), b.top(), 2 * r, 2 * r, 180, -90);
            bar.lineTo(b.right() - r, b.top());
            bar.arcTo(b.right() - 2 * r, b.top(), 2 * r, 2 * r, 90, -90);
            bar.lineTo(b.right(), b.bottom());
            bar.closeSubpath();
        }
        p.fillPath(bar, LabTheme::ink);

        QFont f = font();
        f.setWeight(QFont::DemiBold);
        p.setFont(f);
        p.setPen(LabTheme::inkText);
        const int left = 12;
        const int right = collapseBtn->x() - 8;
        const QString shown = QFontMetrics(f).elidedText(m_text, Qt::ElideRight, qMax(0, right - left));
        p.drawText(QRect(left, 0, qMax(0, right - left), height()), Qt::AlignVCenter | Qt::AlignLeft, shown);
    }

private:
    QString m_text;
    bool m_collapsed = false;
};

// Three slanted ticks in the bottom-right corner. Dragging them resizes the window.
class SizeGrip : public QWidget {
public:
    explicit SizeGrip(QWidget *parent) : QWidget(parent) {
        setFixedSize(14, 14);
        setCursor(Qt::SizeFDiagCursor);
        setAttribute(Qt::WA_Hover);
        setToolTip("Drag to resize");
    }

    // Called while dragging with the window size (in screen pixels) the drag asks for
    std::function<void(const QSize &)> onResize;

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen((underMouse() || m_dragging) ? LabTheme::ink : LabTheme::handleHot,
                      1.5, Qt::SolidLine, Qt::RoundCap));
        const qreal w = width(), h = height(), s = 3.6;
        for (int i = 1; i <= 3; ++i)
            p.drawLine(QPointF(w - 2 - s * i, h - 2), QPointF(w - 2, h - 2 - s * i));
    }

    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton) { e->ignore(); return; }
        m_dragging = true;
        m_startGlobal = globalPoint(e);
        m_startSize = parentWidget()->size();
        parentWidget()->raise();
        update();
        e->accept();   // keeps the press from starting a window drag
    }

    void mouseMoveEvent(QMouseEvent *e) override {
        if (!m_dragging || !onResize) return;
        const QPoint d = globalPoint(e) - m_startGlobal;
        onResize(QSize(m_startSize.width() + d.x(), m_startSize.height() + d.y()));
        e->accept();
    }

    void mouseReleaseEvent(QMouseEvent *e) override {
        m_dragging = false;
        update();
        e->accept();
    }

private:
    static QPoint globalPoint(const QMouseEvent *e) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        return e->globalPosition().toPoint();
#else
        return e->globalPos();
#endif
    }

    bool m_dragging = false;
    QPoint m_startGlobal;
    QSize m_startSize;
};

// Shared look for the table inside a floating window and for the one in a tab
void styleTableView(QTableView *table, int rowHeight, qreal extraPointSize)
{
    // Numbers line up in a monospaced face; headers keep the interface font
    QFont mono;
    mono.setFamilies({"Cascadia Mono", "Consolas", "DejaVu Sans Mono", "Menlo", "monospace"});
    mono.setStyleHint(QFont::Monospace);
    mono.setPointSizeF(QApplication::font().pointSizeF() + extraPointSize);
    table->setFont(mono);

    QFont headerFont = QApplication::font();
    headerFont.setPointSizeF(headerFont.pointSizeF() + extraPointSize);
    headerFont.setWeight(QFont::DemiBold);
    table->horizontalHeader()->setFont(headerFont);
    table->verticalHeader()->setFont(mono);

    // The model has its own Index column, and the real index can be huge, so the
    // numbered row header is hidden (a fixed-width header would clip big numbers).
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setWordWrap(false);
    table->setTextElideMode(Qt::ElideRight);

    table->setAlternatingRowColors(true);
    table->setShowGrid(true);
    table->horizontalHeader()->setHighlightSections(false);
    table->verticalHeader()->setHighlightSections(false);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    table->verticalHeader()->setDefaultSectionSize(rowHeight);
    table->setStyleSheet(
        "QTableView { background: #FDFEFC; alternate-background-color: #F4F8F2;"
        "  gridline-color: #E0E9DC; border: 1px solid #CBD8C7; color: #1D2B29;"
        "  selection-background-color: #CDE2D6; selection-color: #1E4B46; }"
        "QHeaderView::section { background: #E8F0E5; color: #24433F; border: none; padding: 3px 6px; }"
        "QHeaderView::section:horizontal { border-right: 1px solid #D3DFCF; border-bottom: 1px solid #BDCCB8; }"
        "QHeaderView::section:vertical { color: #6E8A84; border-right: 1px solid #BDCCB8;"
        "  border-bottom: 1px solid #D3DFCF; }"
        "QTableCornerButton::section { background: #E8F0E5; border: none;"
        "  border-right: 1px solid #BDCCB8; border-bottom: 1px solid #BDCCB8; }");
}

// Digit columns share the available width. Index and the fractional-point column
// stay content-sized; ResizeToContents stays bounded for the large generated tables.
void applyColumnLayout(QTableView *table, int defaultWidth)
{
    QHeaderView *h = table->horizontalHeader();
    h->setDefaultSectionSize(defaultWidth);
    h->setMinimumSectionSize(20);
    h->setStretchLastSection(false);
    const int columns = table->model() ? table->model()->columnCount() : 0;
    for (int c = 0; c < columns; ++c) {
        const QString title = table->model()->headerData(c, Qt::Horizontal, Qt::DisplayRole).toString();
        const bool isDotColumn = title == QStringLiteral("dot");
        if (isDotColumn) {
            table->setItemDelegateForColumn(c, new DotColumnDelegate(table));
            QFont dotFont = table->font();
            dotFont.setPointSizeF(qMax(28.0, dotFont.pointSizeF() * 2.5));
            const int dotRowHeight = QFontMetrics(dotFont).height() + 6;
            table->verticalHeader()->setDefaultSectionSize(
                qMax(table->verticalHeader()->defaultSectionSize(), dotRowHeight));
        }
        h->setSectionResizeMode(c, c == 0 || isDotColumn
                                      ? QHeaderView::ResizeToContents
                                      : QHeaderView::Stretch);
    }
}

// Only shown for tables with more than one page (more than 50 million rows):
// previous / next page, a page box and "go to index". Numbers are typed as decimal
// text because they can have thousands of digits.
QWidget *makePageBar(GeneratorTableModel *model, QTableView *view, QWidget *parent)
{
    auto *bar = new QWidget(parent);
    auto *row = new QHBoxLayout(bar);
    row->setContentsMargins(0, 0, 0, 0);

    auto *prev = new QToolButton(bar);
    prev->setArrowType(Qt::LeftArrow);
    prev->setToolTip("Previous page");
    auto *next = new QToolButton(bar);
    next->setArrowType(Qt::RightArrow);
    next->setToolTip("Next page");
    auto *pageEdit = new QLineEdit(bar);
    pageEdit->setMaximumWidth(220);
    pageEdit->setToolTip("Page number (1-based). Press Enter to go.");
    auto *of = new QLabel(QString("of %1 pages (%2 rows each)")
                              .arg(model->pageCount().toString())
                              .arg(GeneratorTableModel::kPageRows), bar);
    auto *gotoEdit = new QLineEdit(bar);
    gotoEdit->setPlaceholderText("Go to index...");
    gotoEdit->setMaximumWidth(260);
    auto *gotoButton = new QPushButton("Go", bar);

    row->addWidget(new QLabel("Page", bar));
    row->addWidget(prev);
    row->addWidget(pageEdit);
    row->addWidget(next);
    row->addWidget(of);
    row->addStretch();
    row->addWidget(gotoEdit);
    row->addWidget(gotoButton);

    QPointer<GeneratorTableModel> m(model);
    auto refresh = [m, pageEdit, prev, next] {
        if (!m) return;
        BigUInt shown = m->page();
        shown.addSmall(1);
        pageEdit->setText(shown.toString());
        prev->setEnabled(!m->page().isZero());
        next->setEnabled(shown < m->pageCount());
    };
    QObject::connect(model, &GeneratorTableModel::pageChanged, bar, refresh);
    refresh();

    QObject::connect(prev, &QToolButton::clicked, bar, [m] {
        BigUInt p = m ? m->page() : BigUInt();
        if (m && p.subSmall(1)) m->setPage(p);
    });
    QObject::connect(next, &QToolButton::clicked, bar, [m] {
        if (!m) return;
        BigUInt p = m->page();
        p.addSmall(1);
        m->setPage(p);
    });
    QObject::connect(pageEdit, &QLineEdit::returnPressed, bar, [m, pageEdit, refresh] {
        bool ok = false;
        BigUInt p = BigUInt::fromDecimal(pageEdit->text(), &ok);
        if (m && ok && p.subSmall(1) && m->setPage(p))
            return;
        refresh();                                   // bad input: put the real page back
    });

    auto goToIndex = [m, view, gotoEdit] {
        bool ok = false;
        const BigUInt target = BigUInt::fromDecimal(gotoEdit->text(), &ok);
        const int r = (m && ok) ? m->jumpTo(target) : -1;
        gotoEdit->setStyleSheet(r < 0 ? "color: #B3261E;" : QString());   // red = not a valid index
        if (r >= 0) {
            view->selectRow(r);
            view->scrollTo(m->index(r, 0), QAbstractItemView::PositionAtTop);
        }
    };
    QObject::connect(gotoButton, &QPushButton::clicked, bar, goToIndex);
    QObject::connect(gotoEdit, &QLineEdit::returnPressed, bar, goToIndex);
    QObject::connect(gotoEdit, &QLineEdit::textChanged, bar, [gotoEdit] { gotoEdit->setStyleSheet(QString()); });
    return bar;
}

} // namespace

FloatingTable::FloatingTable(const QString &entityName, QWidget *parent)
    : FloatingTable(entityName, nullptr, parent)
{
}

FloatingTable::FloatingTable(const QString &entityName, QAbstractItemModel *model, QWidget *parent)
    : QFrame(parent), m_name(entityName)
{
    setFrameShape(QFrame::NoFrame);
    setStyleSheet(QString("FloatingTable { background: %1; border: 1px solid %2; border-radius: %3px; }")
                      .arg(LabTheme::card.name(), LabTheme::cardEdge.name())
                      .arg(LabTheme::cardRadius));
    setFixedSize(320, 240);
    m_baseGeometry = QRect(0, 0, 320, 240);

    // Soft shadow lifts the window off the paper
    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(22);
    shadow->setOffset(0, 5);
    shadow->setColor(LabTheme::shadow);
    setGraphicsEffect(shadow);

    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(1, 1, 1, 1);   // keeps the card border visible around the title bar
    main->setSpacing(0);

    auto *titleBar = new TitleBar(entityName, this);
    titleBar->setObjectName("titleBar");
    main->addWidget(titleBar);

    m_body = new QWidget(this);
    auto *bodyLayout = new QVBoxLayout(m_body);
    // Paper-coloured mat around the table; the taller bottom edge leaves room for the resize grip
    bodyLayout->setContentsMargins(7, 7, 7, 16);
    m_table = new QTableView(m_body);
    if (model && !model->parent())
        model->setParent(this);          // the window owns it; closing the window frees it
    m_table->setModel(model);
    styleTableView(m_table, 24, 0);
    applyColumnLayout(m_table, 110);
    bodyLayout->addWidget(m_table);
    main->addWidget(m_body);

    // Resize grip floats over the bottom-right corner (it is not in the layout)
    auto *grip = new SizeGrip(this);
    grip->onResize = [this](const QSize &screenSize) {
        QSize base(qRound(screenSize.width() / m_zoom), qRound(screenSize.height() / m_zoom));
        base.setWidth(qBound(kMinBaseSize.width(), base.width(), kMaxBaseSide));
        base.setHeight(qBound(kMinBaseSize.height(), base.height(), kMaxBaseSide));
        m_baseGeometry.setSize(base);   // so zoom and save/load keep the new size
        setFixedSize(int(base.width() * m_zoom), int(base.height() * m_zoom));
    };
    m_grip = grip;

    connect(titleBar->collapseBtn, &QAbstractButton::clicked, this, [this]{ setMinimized(!m_minimized); });
    connect(titleBar->maximizeBtn, &QAbstractButton::clicked, this, [this]{ emit maximizeRequested(this); });
    connect(titleBar->closeBtn, &QAbstractButton::clicked, this, [this]{ emit closed(this); });
    connect(titleBar->hideBtn, &QAbstractButton::clicked, this, [this]{ emit hiddenRequested(this); });
}

QAbstractItemModel* FloatingTable::model() const {
    return m_table->model();
}

void FloatingTable::setMinimized(bool mini) {
    m_minimized = mini;
    m_body->setVisible(!mini);
    m_grip->setVisible(!mini);   // a collapsed window is just a title bar, nothing to resize
    if (auto *bar = static_cast<TitleBar*>(findChild<QWidget*>("titleBar")))
        bar->setCollapsed(mini);
    setFixedHeight(mini ? LabTheme::titleHeight + 2 : int(m_baseGeometry.height() * m_zoom));
}

QWidget* FloatingTable::createDetailView(QWidget *parent) {
    // Paper-coloured page with the table as a sheet on it
    auto *page = new QWidget(parent);
    page->setAutoFillBackground(true);
    QPalette pal = page->palette();
    pal.setColor(QPalette::Window, LabTheme::paper);
    page->setPalette(pal);
    page->setStyleSheet(LabTheme::scrollBarStyle());

    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 16, 16, 16);

    auto *view = new QTableView(page);
    view->setModel(m_table->model());   // same model as the window, so both stay in sync
    styleTableView(view, 30, 1);
    applyColumnLayout(view, 200);

    // Tables with more than one page get a page bar above them
    if (auto *generated = qobject_cast<GeneratorTableModel*>(m_table->model());
        generated && generated->pageCount() > BigUInt(1))
        layout->addWidget(makePageBar(generated, view, page));

    layout->addWidget(view);
    return page;
}

void FloatingTable::resizeEvent(QResizeEvent *e) {
    QFrame::resizeEvent(e);
    if (m_grip) {
        m_grip->move(width() - m_grip->width() - 3, height() - m_grip->height() - 3);
        m_grip->raise();
    }
}

void FloatingTable::applyZoom(double zoom) {
    m_zoom = zoom;
    QRect r(
        int(m_baseGeometry.x() * zoom),
        int(m_baseGeometry.y() * zoom),
        int(m_baseGeometry.width() * zoom),
        int(m_baseGeometry.height() * zoom)
        );
    if (m_minimized) r.setHeight(LabTheme::titleHeight + 2);   // a collapsed window stays a title bar
    setGeometry(r);
    setFixedSize(r.size());
}

QString FloatingTable::toTextLine() const {
    return QString("%1|%2|%3|%4|%5")
    .arg(m_name)
        .arg(m_baseGeometry.x()).arg(m_baseGeometry.y())
        .arg(m_baseGeometry.width()).arg(m_baseGeometry.height());
}

FloatingTable* FloatingTable::fromTextLine(const QString &line, QWidget *parent) {
    auto parts = line.split("|");
    if (parts.size() < 5) return nullptr;
    auto *t = new FloatingTable(parts[0], parent);
    QRect r(parts[1].toInt(), parts[2].toInt(), parts[3].toInt(), parts[4].toInt());
    t->setBaseGeometry(r);
    t->setGeometry(r);
    return t;
}

void FloatingTable::mousePressEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton && !(e->modifiers() & Qt::ControlModifier)) {
        m_dragOffset = e->pos();
        m_dragging = true;
        raise();
    }
    QFrame::mousePressEvent(e);
}

void FloatingTable::mouseMoveEvent(QMouseEvent *e) {
    if (m_dragging) {
        QPoint newPos = mapToParent(e->pos() - m_dragOffset);
        move(newPos);
        // Update base geometry so zoom keeps new position
        m_baseGeometry.moveTo(newPos);
    }
}

void FloatingTable::mouseReleaseEvent(QMouseEvent *e) {
    m_dragging = false;
    QFrame::mouseReleaseEvent(e);
}
