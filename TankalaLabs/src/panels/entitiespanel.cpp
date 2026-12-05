#include "entitiespanel.h"
#include "dialogs/combinatorialstructuredialog.h"
#include "dialogs/numbersystemdialog.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace {

// Everything that differs between the entity types lives in this one table.
struct TypeInfo {
    const char *button;   // text of the create button
    const char *legend;   // short text for the legend
    const char *color;
};
const TypeInfo kTypes[] = {
    {"Number System",           "Number",     "#2E5E9E"},
    {"Combinatorial Structure", "Structure",  "#C7792E"},
    {"Functional Object",       "Functional", "#2E9E5E"},
};

// Per-item data
const int TypeRole = Qt::UserRole;
const int VisibleRole = Qt::UserRole + 1;

// Small rounded square in the type colour
QPixmap colorSquare(const QString &color)
{
    QPixmap pm(32, 32);
    pm.setDevicePixelRatio(2);        // 16x16 logical, sharp on HiDPI
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(color));
    p.drawRoundedRect(QRectF(3, 3, 10, 10), 2, 2);
    return pm;
}

// Eye icon drawn in code, so no image files are needed
QIcon eyeIcon(bool open)
{
    QPixmap pm(32, 32);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);

    const QColor ink(open ? "#222222" : "#AAAAAA");
    p.setPen(QPen(ink, 1.4));
    QPainterPath outline;
    outline.moveTo(1, 8);
    outline.quadTo(8, 0, 15, 8);
    outline.quadTo(8, 16, 1, 8);
    p.drawPath(outline);
    p.setBrush(ink);
    p.drawEllipse(QPointF(8, 8), 2.4, 2.4);
    if (!open)
        p.drawLine(QPointF(3, 14), QPointF(13, 2));   // strike-through
    return QIcon(pm);
}

} // namespace

EntitiesPanel::EntitiesPanel(QWidget *parent) : QWidget(parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(5, 5, 5, 5);
    root->setSpacing(5);

    // ---- Header: title + show/hide-all eye ----
    auto *header = new QHBoxLayout();
    auto *title = new QLabel("Entities", this);
    title->setStyleSheet("font-weight: bold;");
    m_allEye = new QToolButton(this);
    m_allEye->setIcon(eyeIcon(true));
    m_allEye->setAutoRaise(true);
    m_allEye->setToolTip("Show / hide all");
    header->addWidget(title);
    header->addStretch();
    header->addWidget(m_allEye);
    root->addLayout(header);

    // ---- Legend ----
    auto *legend = new QHBoxLayout();
    legend->setSpacing(4);
    for (const TypeInfo &t : kTypes) {
        auto *square = new QLabel(this);
        square->setPixmap(colorSquare(t.color));
        legend->addWidget(square);
        legend->addWidget(new QLabel(t.legend, this));
        legend->addSpacing(6);
    }
    legend->addStretch();
    root->addLayout(legend);

    // ---- Entity list: column 0 = square + name, column 1 = eye ----
    m_list = new QTreeWidget(this);
    m_list->setColumnCount(2);
    m_list->setIconSize(QSize(16, 16));
    m_list->setHeaderHidden(true);
    m_list->setRootIsDecorated(false);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    m_list->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_list->header()->setStretchLastSection(false);
    m_list->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_list->header()->setSectionResizeMode(1, QHeaderView::Fixed);
    m_list->header()->resizeSection(1, 30);
    root->addWidget(m_list, 1);   // takes all spare height

    // ---- Create buttons ----
    // FunctionalObject (last in the enum) gets no button of its own
    for (int i = 0; i < FunctionalObject; ++i) {
        const TypeInfo &t = kTypes[i];
        auto *button = new QPushButton(QString("+  ") + t.button, this);
        button->setCursor(Qt::PointingHandCursor);
        button->setStyleSheet(QString(
            "QPushButton { background: %1; color: white; border: none;"
            "              border-radius: 4px; padding: 7px; font-weight: bold; }"
            "QPushButton:hover { background: %2; }"
            "QPushButton:pressed { background: %3; }")
            .arg(t.color,
                 QColor(t.color).lighter(112).name(),
                 QColor(t.color).darker(115).name()));
        connect(button, &QPushButton::clicked, this, [this, i] {
            if (i == NumberSystem) {
                NumberSystemDialog dialog(window());
                dialog.exec();   // modal: blocks until closed
            } else if (i == CombinatorialStructure) {
                CombinatorialStructureDialog dialog(window());
                dialog.exec();
            }
        });
        root->addWidget(button);
    }

    // ---- Behaviour ----
    connect(m_allEye, &QToolButton::clicked, this, &EntitiesPanel::toggleAll);
    connect(m_list, &QTreeWidget::customContextMenuRequested,
            this, &EntitiesPanel::showContextMenu);
    connect(m_list, &QTreeWidget::itemClicked, this,
            [this](QTreeWidgetItem *item, int column) {
                if (column == 1)
                    setEntityVisible(item, !item->data(0, VisibleRole).toBool());
            });
    connect(m_list, &QTreeWidget::itemDoubleClicked, this,
            [this](QTreeWidgetItem *item, int column) {
                if (column == 0)
                    m_list->editItem(item, 0);   // rename
            });
}

QTreeWidgetItem *EntitiesPanel::addEntity(Type type, const QString &name)
{
    auto *item = new QTreeWidgetItem(m_list);
    item->setText(0, name);
    item->setIcon(0, QIcon(colorSquare(kTypes[type].color)));
    item->setData(0, TypeRole, type);
    item->setFlags(item->flags() | Qt::ItemIsEditable);
    setEntityVisible(item, true);
    emit entityAdded(item);
    return item;
}

void EntitiesPanel::setEntityVisible(QTreeWidgetItem *item, bool visible)
{
    item->setData(0, VisibleRole, visible);
    item->setIcon(1, eyeIcon(visible));
    emit entityVisibilityChanged(item, visible);
}

void EntitiesPanel::toggleAll()
{
    // If anything is hidden, show everything; otherwise hide everything
    bool anyHidden = false;
    for (int i = 0; i < m_list->topLevelItemCount(); ++i)
        anyHidden |= !m_list->topLevelItem(i)->data(0, VisibleRole).toBool();

    for (int i = 0; i < m_list->topLevelItemCount(); ++i)
        setEntityVisible(m_list->topLevelItem(i), anyHidden);
}

void EntitiesPanel::showContextMenu(const QPoint &pos)
{
    QTreeWidgetItem *item = m_list->itemAt(pos);
    if (!item)
        return;

    QMenu menu(this);
    QAction *rename = menu.addAction("Rename");
    QAction *duplicate = menu.addAction("Duplicate");
    QAction *remove = menu.addAction("Delete");

    QAction *chosen = menu.exec(m_list->viewport()->mapToGlobal(pos));
    if (chosen == rename) {
        m_list->editItem(item, 0);
    } else if (chosen == duplicate) {
        addEntity(static_cast<Type>(item->data(0, TypeRole).toInt()),
                  item->text(0) + " (copy)");
    } else if (chosen == remove) {
        delete item;
    }
}
