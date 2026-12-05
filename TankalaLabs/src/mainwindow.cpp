#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "panels/entitiespanel.h"
#include "ribbon/ribbonbar.h"
#include "ribbon/ribbonbutton.h"
#include "ribbon/ribbongroup.h"
#include "ribbon/ribbonpage.h"
#include "canvaswidget.h"
#include "floatingtable.h"
#include "generatortablemodel.h"
#include "objectregistry.h"

#include <QDockWidget>
#include <QPainter>
#include <QPixmap>
#include <QScrollBar>
#include <QStyle>
#include <QTabBar>
#include <QToolBar>
#include <QTabWidget>

namespace {

QIcon zoomActionIcon(bool zoomIn)
{
    QPixmap pixmap(64, 64);
    pixmap.setDevicePixelRatio(2);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor("#263238"), 2.2, Qt::SolidLine, Qt::RoundCap));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(QRectF(4, 4, 19, 19));
    painter.drawLine(QPointF(19, 19), QPointF(27, 27));
    painter.drawLine(QPointF(9, 13.5), QPointF(18, 13.5));
    if (zoomIn)
        painter.drawLine(QPointF(13.5, 9), QPointF(13.5, 18));

    return QIcon(pixmap);
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_tabs = ui->tabWidget;

    // Entities dock: the panel draws its own header, so hide the dock's
    ui->entitiesDock->setTitleBarWidget(new QWidget(ui->entitiesDock));
    ui->entitiesDock->setWidget(new EntitiesPanel(ui->entitiesDock));
    setWindowTitle("TankalaLabs");

    auto *ribbon = new RibbonBar(this);
    // A fixed toolbar sits directly below the .ui menu bar
    auto *ribbonToolBar = new QToolBar(this);
    ribbonToolBar->setObjectName("ribbonToolBar");
    ribbonToolBar->setMovable(false);
    ribbonToolBar->setFloatable(false);
    ribbonToolBar->setContextMenuPolicy(Qt::PreventContextMenu);
    ribbonToolBar->setStyleSheet("#ribbonToolBar { border: none; padding: 0; spacing: 0; }");
    ribbonToolBar->layout()->setContentsMargins(0, 0, 0, 0);
    ribbon->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ribbonToolBar->addWidget(ribbon);
    addToolBar(Qt::TopToolBarArea, ribbonToolBar);

    connect(ui->actionExit, &QAction::triggered, this, &QWidget::close);

    auto *viewPage = ribbon->addPage("View");
    auto *workingArea = viewPage->addGroup("Working Area");
    auto *zoomIn = new RibbonButton("Zoom In", zoomActionIcon(true));
    auto *zoomOut = new RibbonButton("Zoom Out", zoomActionIcon(false));
    auto *resetZoom = new RibbonButton("Reset Zoom", style()->standardIcon(QStyle::SP_BrowserReload));
    for (RibbonButton *button : {zoomIn, zoomOut, resetZoom})
        button->setSizeMode(RibbonButton::Large);
    zoomIn->setToolTip("Increase working-area zoom");
    zoomOut->setToolTip("Decrease working-area zoom");
    resetZoom->setToolTip("Reset working-area zoom to 100%");
    workingArea->contentLayout()->addWidget(zoomIn);
    workingArea->contentLayout()->addWidget(zoomOut);
    workingArea->contentLayout()->addWidget(resetZoom);

    connect(zoomIn, &QToolButton::clicked, this, [this] {
        if (m_canvasScroll && m_canvasScroll->canvas())
            m_canvasScroll->canvas()->setZoom(m_canvasScroll->canvas()->zoom() + 0.1);
    });
    connect(zoomOut, &QToolButton::clicked, this, [this] {
        if (m_canvasScroll && m_canvasScroll->canvas())
            m_canvasScroll->canvas()->setZoom(m_canvasScroll->canvas()->zoom() - 0.1);
    });
    connect(resetZoom, &QToolButton::clicked, this, [this] {
        if (m_canvasScroll && m_canvasScroll->canvas())
            m_canvasScroll->canvas()->resetZoom();
    });

    ui->actionCollapse_Ribbon->setCheckable(true);
    connect(ui->actionCollapse_Ribbon, &QAction::toggled,
            ribbon, &RibbonBar::setCollapsed);
    connect(ribbon, &RibbonBar::collapsedChanged, this, [this](bool collapsed) {
        ui->actionCollapse_Ribbon->setChecked(collapsed);
        ui->actionCollapse_Ribbon->setText(
            collapsed ? QStringLiteral("Expand Ribbon") : QStringLiteral("Collapse Ribbon"));
    });
    ui->actionCollapse_Ribbon->setShortcut(QKeySequence("Ctrl+F1"));
    addAction(ui->actionCollapse_Ribbon);

    // View menu: show/hide the docks and stay in sync with their close buttons
    auto bindDock = [](QAction *action, QDockWidget *dock) {
        action->setCheckable(true);
        action->setChecked(true);
        connect(action, &QAction::triggered, dock, &QWidget::setVisible);
        connect(dock->toggleViewAction(), &QAction::toggled, action, &QAction::setChecked);
    };
    bindDock(ui->actionShow_Entities_Panel, ui->entitiesDock);
    bindDock(ui->actionShow_Properties_Panel, ui->propertiesDock);

    // Every new math structure gets its own tab, and tabs can be closed
    m_tabs->setTabsClosable(true);

    // Tab 0: the Working Canvas, always open
    auto* canvas = new CanvasWidget();
    m_canvasScroll = new CanvasScrollArea();
    m_canvasScroll->setWidget(canvas);
    int canvasIndex = m_tabs->addTab(m_canvasScroll, "Working Canvas");

    // Remove the close button from this tab only. The side depends on the
    // platform style, so clear both.
    m_tabs->tabBar()->setTabButton(canvasIndex, QTabBar::RightSide, nullptr);
    m_tabs->tabBar()->setTabButton(canvasIndex, QTabBar::LeftSide, nullptr);

    // Closing any other tab
    connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int index) {
        QWidget *page = m_tabs->widget(index);
        if (page == m_canvasScroll) return; // safety net, the canvas never closes
        for (auto it = m_entityTabs.begin(); it != m_entityTabs.end(); ++it) {
            if (it.value() == page) { m_entityTabs.erase(it); break; }
        }
        m_tabs->removeTab(index);
        page->deleteLater();
    });

    // The maximize button on a floating window opens its table in a tab of its own
    connect(canvas, &CanvasWidget::entityMaximizeRequested, this, [this](FloatingTable *t) {
        if (QWidget *existing = m_entityTabs.value(t)) {   // already open, just switch to it
            m_tabs->setCurrentWidget(existing);
            return;
        }
        QWidget *page = t->createDetailView();
        const int index = m_tabs->addTab(page, t->entityName());
        m_tabs->setTabToolTip(index, t->entityName());
        m_tabs->setCurrentIndex(index);
        m_entityTabs.insert(t, page);
    });

    // When an entity is closed its tab goes with it
    connect(canvas, &CanvasWidget::entityRemoved, this, [this](FloatingTable *t) {
        if (QWidget *page = m_entityTabs.take(t)) {
            m_tabs->removeTab(m_tabs->indexOf(page));
            page->deleteLater();
        }
    });

    // ------------------------------------------------------------------
    //  Registry -> screen. Number systems and functional number systems share
    //  the generator/model/view path for floating tables and detail tabs.
    // ------------------------------------------------------------------
    auto &registry = ObjectRegistry::instance();

    connect(&registry, &ObjectRegistry::objectAdded, this,
            [this, canvas](ObjectType type, const QString &name) {
        std::shared_ptr<const TableGenerator> generator;
        if (type == ObjectType::NS) {
            const NSData *ns = ObjectRegistry::instance().get<NSData>(name);
            if (!ns)
                return;
            generator = ns->generator;
        } else if (type == ObjectType::FNS) {
            const FNSData *fns = ObjectRegistry::instance().get<FNSData>(name);
            if (!fns)
                return;
            generator = fns->generator;
        } else {
            return;                                   // other object types come later
        }

        // First free spot near the top-left of what the user is looking at
        const double zoom = canvas->zoom();
        const QPoint viewTopLeft(int(m_canvasScroll->horizontalScrollBar()->value() / zoom),
                                 int(m_canvasScroll->verticalScrollBar()->value() / zoom));
        const int step = 36 * (m_spawnCount++ % 10);
        const QPoint pos = viewTopLeft + QPoint(40 + step, 40 + step);

        auto *model = new GeneratorTableModel(std::move(generator));   // window takes ownership
        FloatingTable *table = canvas->addEntity(name, model, pos);
        m_tables.insert(ObjectKey{type, name}, table);
    });

    // Object deleted from the registry -> its window goes too
    connect(&registry, &ObjectRegistry::objectRemoved, this,
            [this, canvas](ObjectType type, const QString &name) {
        if (FloatingTable *t = m_tables.take(ObjectKey{type, name}))
            canvas->removeEntity(t);
    });

    // Window closed by the user -> forget it (the registry object stays)
    connect(canvas, &CanvasWidget::entityRemoved, this, [this](FloatingTable *t) {
        for (auto it = m_tables.begin(); it != m_tables.end(); ) {
            if (it.value() == t) it = m_tables.erase(it);
            else ++it;
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
