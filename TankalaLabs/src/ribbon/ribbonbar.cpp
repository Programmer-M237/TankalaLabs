#include "ribbonbar.h"
#include "ribbonpage.h"

#include <QHBoxLayout>
#include <QMenu>
#include <QPainter>
#include <QPixmap>
#include <QStackedWidget>
#include <QTabBar>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

QIcon collapseIcon(bool collapsed)
{
    QPixmap pixmap(32, 32);
    pixmap.setDevicePixelRatio(2);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor("#40536B"), 1.7, Qt::SolidLine, Qt::RoundCap,
                        Qt::RoundJoin));
    const qreal leftY = collapsed ? 6.5 : 9.5;
    const qreal centerY = collapsed ? 10.0 : 6.0;
    painter.drawLine(QPointF(4.0, leftY), QPointF(8.0, centerY));
    painter.drawLine(QPointF(8.0, centerY), QPointF(12.0, leftY));
    return QIcon(pixmap);
}

} // namespace

RibbonBar::RibbonBar(QWidget *parent) : QWidget(parent)
{
    setObjectName("ribbonBar");
    setAttribute(Qt::WA_StyledBackground);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *top = new QHBoxLayout();
    top->setContentsMargins(0, 0, 0, 0);
    top->setSpacing(0);

    m_tabBar = new QTabBar(this);
    m_tabBar->setExpanding(false);
    m_tabBar->setDrawBase(false);
    top->addWidget(m_tabBar);
    top->addStretch();
    m_collapseButton = new QToolButton(this);
    m_collapseButton->setObjectName("ribbonCollapseButton");
    m_collapseButton->setAutoRaise(true);
    m_collapseButton->setFocusPolicy(Qt::StrongFocus);
    m_collapseButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_collapseButton->setIconSize(QSize(16, 16));
    m_collapseButton->setFixedSize(32, 28);
    m_collapseButton->setCursor(Qt::PointingHandCursor);
    top->addWidget(m_collapseButton);
    layout->addLayout(top);

    m_stack = new QStackedWidget(this);
    m_stack->setObjectName("ribbonStack");
    m_stack->setFixedHeight(104);
    layout->addWidget(m_stack);

    connect(m_tabBar, &QTabBar::currentChanged,
            m_stack, &QStackedWidget::setCurrentIndex);
    connect(m_tabBar, &QTabBar::tabBarDoubleClicked, this,
            [this](int) { setCollapsed(!m_collapsed); });
    connect(m_collapseButton, &QToolButton::clicked, this,
            [this] { setCollapsed(!m_collapsed); });
    updateCollapseButton();

    setStyleSheet(R"(
        #ribbonBar { background: #F4F7FB; }
        #fileButton { background: #2B579A; color: white; border: none; font-weight: 600; }
        #fileButton::menu-indicator { image: none; }
        QTabBar { background: #F4F7FB; }
        QTabBar::tab { background: transparent; color: #526174; border: none;
                       border-bottom: 3px solid transparent;
                       height: 32px; padding: 0 18px; font-weight: 500; }
        QTabBar::tab:hover { background: #E9EFF7; color: #244F86; }
        QTabBar::tab:selected { background: #FFFFFF; color: #1F4E8C;
                                border-bottom: 3px solid #2B579A; font-weight: 600; }
        #ribbonCollapseButton { background: transparent; border: 1px solid transparent;
                                border-radius: 6px; padding: 2px; }
        #ribbonCollapseButton:hover { background: #E4ECF6; border-color: #D1DCEB; }
        #ribbonCollapseButton:pressed { background: #D6E2F0; }
        #ribbonCollapseButton:focus { border: 1px solid #6B9BD0; }
        #ribbonStack { background: #FFFFFF; border-top: 1px solid #E6EBF2;
                       border-bottom: 1px solid #CDD7E3; }
        #ribbonGroupTitle { color: #65758A; font-size: 10px; font-weight: 600;
                            padding-top: 2px; }
        #ribbonGroupSeparator { background: #DCE4EE; }
        RibbonButton { background: transparent; color: #263445;
                       border: 1px solid transparent; border-radius: 6px; padding: 3px; }
        RibbonButton:hover { background: #EEF4FB; border-color: #D5E3F2; }
        RibbonButton:pressed, RibbonButton:checked { background: #DCEAF8; border-color: #AFC9E5; }
        RibbonButton[popupMode="1"] { padding-right: 14px; }
        RibbonButton::menu-button { width: 14px; border: none; }
    )");
}

RibbonPage *RibbonBar::addPage(const QString &title)
{
    auto *page = new RibbonPage(m_stack);
    m_stack->addWidget(page);   // page first, so the indexes match
    m_tabBar->addTab(title);
    return page;
}

void RibbonBar::setCollapsed(bool collapsed)
{
    if (m_collapsed == collapsed)
        return;
    m_collapsed = collapsed;
    m_stack->setVisible(!collapsed);
    updateCollapseButton();
    updateGeometry();
    emit collapsedChanged(m_collapsed);
}

void RibbonBar::updateCollapseButton()
{
    m_collapseButton->setIcon(collapseIcon(m_collapsed));
    const QString action = m_collapsed ? QStringLiteral("Expand") : QStringLiteral("Collapse");
    m_collapseButton->setToolTip(action + QStringLiteral(" the Ribbon"));
    m_collapseButton->setAccessibleName(action + QStringLiteral(" Ribbon"));
}
