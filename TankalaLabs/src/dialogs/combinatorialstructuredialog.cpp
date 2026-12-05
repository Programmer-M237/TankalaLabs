#include "combinatorialstructuredialog.h"
#include "ui_combinatorialstructuredialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QScreen>
#include <QStackedWidget>
#include <QTreeWidget>

namespace {

QPixmap hierarchyPixmap(int size, const QColor &color)
{
    QPixmap pm(size * 2, size * 2);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter painter(&pm);
    painter.scale(size / 16.0, size / 16.0);
    painter.fillRect(QRectF(1, 2, 5, 5), color);
    painter.fillRect(QRectF(10, 2, 5, 5), color);
    painter.fillRect(QRectF(10, 10, 5, 5), color);
    painter.fillRect(QRectF(6, 4, 4, 1), color);
    painter.fillRect(QRectF(7.5, 4, 1, 9), color);
    painter.fillRect(QRectF(7.5, 12, 3, 1), color);
    return pm;
}

QIcon searchIcon()
{
    QPixmap pm(32, 32);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter painter(&pm);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor("#868E96"), 1.6));
    painter.drawEllipse(QRectF(2.5, 2.5, 8, 8));
    painter.drawLine(QPointF(9.5, 9.5), QPointF(13.5, 13.5));
    return QIcon(pm);
}

} // namespace

CombinatorialStructureDialog::CombinatorialStructureDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CombinatorialStructureDialog)
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("Create Combinatorial Structure"));
    setWindowFlags(Qt::Window | Qt::CustomizeWindowHint | Qt::WindowTitleHint
                   | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint
                   | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    setWindowModality(Qt::ApplicationModal);
    resize(screen()->geometry().size() * 0.6);

    ui->sidebar->setFixedWidth(qMax(220, qRound(width() * 0.2)));
    ui->sidebar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ui->pages->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_search = ui->search;
    m_tree = ui->typeTree;
    m_pages = ui->pages;
    m_pages->addWidget(createPlaceholderPage());
    m_tree->setRootIsDecorated(false);
    m_tree->setSelectionMode(QAbstractItemView::SingleSelection);

    connect(m_tree, &QTreeWidget::itemSelectionChanged,
            this, &CombinatorialStructureDialog::showSelectedPage);
    connect(m_search, &QLineEdit::textChanged,
            this, &CombinatorialStructureDialog::filterPages);

    setStyleSheet(R"(
        #sidebar { background: #F8F9FA; border-right: 1px solid #DEE2E6; }
        #heading { font-size: 16px; font-weight: bold; color: #212529; }
        #search  { background: white; border: 1px solid #CED4DA;
                   border-radius: 6px; padding: 7px 4px; }
        #search:focus { border: 2px solid #2E9E5E; padding: 6px 3px; }
        #typeTree { background: transparent; border: none; outline: 0; }
        #typeTree::item { height: 30px; color: #343A40; }
        #typeTree::item:hover { background: #E9ECEF; }
        #typeTree::item:selected { background: #DDEBF7; color: #1F4E8C; }
        #pages { background: white; }
        #placeholderText { color: #6C757D; }
    )");

    m_search->setFocus();
}

CombinatorialStructureDialog::~CombinatorialStructureDialog()
{
    delete ui;
}

QWidget *CombinatorialStructureDialog::createPlaceholderPage()
{
    auto *page = new QWidget;
    auto *icon = new QLabel(page);
    icon->setPixmap(hierarchyPixmap(72, QColor("#DEE2E6")));
    icon->setAlignment(Qt::AlignCenter);

    auto *text = new QLabel(
        QStringLiteral("Please select a combinatorial structure type\n"
                       "from the list on the left to begin."),
        page);
    text->setObjectName("placeholderText");
    text->setAlignment(Qt::AlignCenter);

    auto *layout = new QVBoxLayout(page);
    layout->setSpacing(24);
    layout->addStretch();
    layout->addWidget(icon);
    layout->addWidget(text);
    layout->addStretch();
    return page;
}

void CombinatorialStructureDialog::addPage(const QString &title, QWidget *page,
                                           const QString &selectionId)
{
    m_pages->addWidget(page);
    auto *item = new QTreeWidgetItem(m_tree, {title});
    item->setIcon(0, QIcon(hierarchyPixmap(16, QColor("#212529"))));
    item->setToolTip(0, title);
    item->setData(0, Qt::UserRole, selectionId);
}

void CombinatorialStructureDialog::filterPages(const QString &query)
{
    const QString searchText = query.trimmed();
    const bool searchById = searchText.startsWith(QLatin1Char('@')) ||
                            searchText.startsWith(QLatin1Char('#'));
    const QString term = searchById ? searchText.mid(1).trimmed() : searchText;
    QTreeWidgetItem *selectedItem = m_tree->currentItem();

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = m_tree->topLevelItem(i);
        const bool matches = searchText.isEmpty() ||
            (searchById
                 ? item->data(0, Qt::UserRole).toString() == term
                 : item->text(0).contains(term, Qt::CaseInsensitive));
        item->setHidden(!matches);
    }

    if (selectedItem && selectedItem->isHidden())
        m_tree->clearSelection();
}

void CombinatorialStructureDialog::showSelectedPage()
{
    QTreeWidgetItem *selectedItem = m_tree->currentItem();
    const int pageIndex = selectedItem ? m_tree->indexOfTopLevelItem(selectedItem) + 1 : 0;
    m_pages->setCurrentIndex(pageIndex);
}
