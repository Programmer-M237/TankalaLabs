#include "numbersystemdialog.h"
#include "mixedradixnumbersystemwidget.h"
#include "standardnumbersystemwidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QScreen>
#include <QStackedWidget>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace {

// "Hierarchy" icon drawn in code: one box branching into two
QPixmap hierarchyPixmap(int size, const QColor &color)
{
    QPixmap pm(size * 2, size * 2);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.scale(size / 16.0, size / 16.0);      // draw on a 16x16 grid
    p.fillRect(QRectF(1, 2, 5, 5), color);
    p.fillRect(QRectF(10, 2, 5, 5), color);
    p.fillRect(QRectF(10, 10, 5, 5), color);
    p.fillRect(QRectF(6, 4, 4, 1), color);  // connectors
    p.fillRect(QRectF(7.5, 4, 1, 9), color);
    p.fillRect(QRectF(7.5, 12, 3, 1), color);
    return pm;
}

// Magnifying glass for the search box
QIcon searchIcon()
{
    QPixmap pm(32, 32);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor("#868E96"), 1.6));
    p.drawEllipse(QRectF(2.5, 2.5, 8, 8));
    p.drawLine(QPointF(9.5, 9.5), QPointF(13.5, 13.5));
    return QIcon(pm);
}

} // namespace

NumberSystemDialog::NumberSystemDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Create Number System");
    setWindowFlags(Qt::Window | Qt::CustomizeWindowHint | Qt::WindowTitleHint
                   | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint
                   | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    setWindowModality(Qt::ApplicationModal);

    // 60% of the width and height of the screen the window opens on
    resize(screen()->geometry().size() * 0.6);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName("pages");
    m_pages->addWidget(createPlaceholderPage());

    QWidget *sidebar = createSidebar();

    const int sidebarWidth = qMax(220, qRound(width() * 0.2));
    sidebar->setFixedWidth(sidebarWidth);
    sidebar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    m_pages->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(sidebar);
    layout->addWidget(m_pages, 1);

    addPage("Standard Number System", new StandardNumberSystemWidget);
    addPage("Mixed Radix Number System", new MixedRadixNumberSystemWidget);
    connect(m_tree, &QTreeWidget::itemSelectionChanged,
            this, &NumberSystemDialog::showSelectedPage);
    connect(m_search, &QLineEdit::textChanged,
            this, &NumberSystemDialog::filterPages);

    // Ids (#name) keep these rules away from the widgets inside your pages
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

    m_search->setFocus();   // nothing selected at start
}

QWidget *NumberSystemDialog::createSidebar()
{
    auto *sidebar = new QWidget(this);
    sidebar->setObjectName("sidebar");
    sidebar->setAttribute(Qt::WA_StyledBackground);

    auto *heading = new QLabel("Select Type", sidebar);
    heading->setObjectName("heading");

    m_search = new QLineEdit(sidebar);
    m_search->setObjectName("search");
    m_search->setPlaceholderText("Search number system...");
    m_search->addAction(searchIcon(), QLineEdit::LeadingPosition);

    m_tree = new QTreeWidget(sidebar);
    m_tree->setObjectName("typeTree");
    m_tree->setHeaderHidden(true);
    m_tree->setRootIsDecorated(false);   // no child items yet
    m_tree->setSelectionMode(QAbstractItemView::SingleSelection);

    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(12, 20, 12, 12);   // inner padding only
    layout->setSpacing(12);
    layout->addWidget(heading);
    layout->addWidget(m_search);
    layout->addWidget(m_tree, 1);
    return sidebar;
}

QWidget *NumberSystemDialog::createPlaceholderPage()
{
    auto *page = new QWidget;

    auto *icon = new QLabel(page);
    icon->setPixmap(hierarchyPixmap(72, QColor("#DEE2E6")));
    icon->setAlignment(Qt::AlignCenter);

    auto *text = new QLabel("Please select a number system type\n"
                            "from the list on the left to begin.", page);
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

void NumberSystemDialog::addPage(const QString &title, QWidget *page)
{
    m_pages->addWidget(page);   // page first, so it exists when selected
    auto *item = new QTreeWidgetItem(m_tree, {title});
    item->setIcon(0, QIcon(hierarchyPixmap(16, QColor("#212529"))));
    item->setToolTip(0, title);

    const QLabel *selectionIdLabel = page->findChild<QLabel *>(QStringLiteral("label"));
    if (selectionIdLabel && selectionIdLabel->text().startsWith(QStringLiteral("Selection ID:"))) {
        item->setData(0, Qt::UserRole,
                      selectionIdLabel->text().section(QLatin1Char(':'), 1).trimmed());
    }
}

void NumberSystemDialog::filterPages(const QString &query)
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

void NumberSystemDialog::showSelectedPage()
{
    const auto selected = m_tree->selectedItems();
    // +1 because index 0 is the placeholder
    m_pages->setCurrentIndex(
        selected.isEmpty() ? 0 : m_tree->indexOfTopLevelItem(selected.first()) + 1);
}
