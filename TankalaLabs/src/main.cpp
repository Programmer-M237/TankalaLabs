#include "mainwindow.h"
#include "objectregistry.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ObjectRegistry::instance();   // create the registry here, on the GUI thread, before anything uses it
    MainWindow w;
    w.showMaximized();
    return a.exec();
}
