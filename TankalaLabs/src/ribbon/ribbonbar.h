#pragma once
#include <QWidget>

class QMenu;
class QTabBar;
class QToolButton;
class QStackedWidget;
class RibbonPage;

class RibbonBar : public QWidget {
    Q_OBJECT
public:
    explicit RibbonBar(QWidget *parent = nullptr);
    RibbonPage *addPage(const QString &title);
    QMenu *fileMenu() const { return m_fileMenu; }
    void setCollapsed(bool collapsed);
    bool isCollapsed() const { return m_collapsed; }

signals:
    void collapsedChanged(bool collapsed);

private:
    void updateCollapseButton();

    QToolButton *m_fileButton;
    QMenu *m_fileMenu;
    QTabBar *m_tabBar;
    QStackedWidget *m_stack;
    QToolButton *m_collapseButton;
    bool m_collapsed = false;
};
