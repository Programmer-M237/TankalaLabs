#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QHash>
#include <QMainWindow>

#include "objectregistry.h"   // ObjectKey, used as a QHash key

class QTabWidget;
class CanvasScrollArea;
class FloatingTable;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QTabWidget *m_tabs = nullptr;
    CanvasScrollArea *m_canvasScroll = nullptr;

    // Tab opened by an entity's maximize button, so a second click finds it again
    QHash<FloatingTable*, QWidget*> m_entityTabs;

    // The floating window of every registry object that has one
    QHash<ObjectKey, FloatingTable*> m_tables;
    int m_spawnCount = 0;   // staggers new windows so they do not stack exactly
};
#endif // MAINWINDOW_H
