# -*- coding: utf-8 -*-

################################################################################
## Form generated from reading UI file 'mainwindow.ui'
##
## Created by: Qt User Interface Compiler version 6.10.1
##
## WARNING! All changes made in this file will be lost when recompiling UI file!
################################################################################

from PySide6.QtCore import (QCoreApplication, QDate, QDateTime, QLocale,
    QMetaObject, QObject, QPoint, QRect,
    QSize, QTime, QUrl, Qt)
from PySide6.QtGui import (QAction, QBrush, QColor, QConicalGradient,
    QCursor, QFont, QFontDatabase, QGradient,
    QIcon, QImage, QKeySequence, QLinearGradient,
    QPainter, QPalette, QPixmap, QRadialGradient,
    QTransform)
from PySide6.QtWidgets import (QApplication, QDockWidget, QMainWindow, QMenu,
    QMenuBar, QSizePolicy, QStatusBar, QTabWidget,
    QVBoxLayout, QWidget)

class Ui_MainWindow(object):
    def setupUi(self, MainWindow):
        if not MainWindow.objectName():
            MainWindow.setObjectName(u"MainWindow")
        MainWindow.resize(1057, 785)
        self.actionNew = QAction(MainWindow)
        self.actionNew.setObjectName(u"actionNew")
        self.actionOpen = QAction(MainWindow)
        self.actionOpen.setObjectName(u"actionOpen")
        self.actionRecent_Files = QAction(MainWindow)
        self.actionRecent_Files.setObjectName(u"actionRecent_Files")
        self.actionSave = QAction(MainWindow)
        self.actionSave.setObjectName(u"actionSave")
        self.actionSave_As = QAction(MainWindow)
        self.actionSave_As.setObjectName(u"actionSave_As")
        self.actionExit = QAction(MainWindow)
        self.actionExit.setObjectName(u"actionExit")
        self.actionUndo = QAction(MainWindow)
        self.actionUndo.setObjectName(u"actionUndo")
        self.actionRedo = QAction(MainWindow)
        self.actionRedo.setObjectName(u"actionRedo")
        self.actionCut = QAction(MainWindow)
        self.actionCut.setObjectName(u"actionCut")
        self.actionCopy = QAction(MainWindow)
        self.actionCopy.setObjectName(u"actionCopy")
        self.actionPaste = QAction(MainWindow)
        self.actionPaste.setObjectName(u"actionPaste")
        self.actionSettings = QAction(MainWindow)
        self.actionSettings.setObjectName(u"actionSettings")
        self.actionShow_Properties_Panel = QAction(MainWindow)
        self.actionShow_Properties_Panel.setObjectName(u"actionShow_Properties_Panel")
        self.actionShow_Entities_Panel = QAction(MainWindow)
        self.actionShow_Entities_Panel.setObjectName(u"actionShow_Entities_Panel")
        self.actionCollapse_Ribbon = QAction(MainWindow)
        self.actionCollapse_Ribbon.setObjectName(u"actionCollapse_Ribbon")
        self.actionAbout_TankalaLabs = QAction(MainWindow)
        self.actionAbout_TankalaLabs.setObjectName(u"actionAbout_TankalaLabs")
        self.actionHelp_Manual = QAction(MainWindow)
        self.actionHelp_Manual.setObjectName(u"actionHelp_Manual")
        self.centralwidget = QWidget(MainWindow)
        self.centralwidget.setObjectName(u"centralwidget")
        self.centralLayout = QVBoxLayout(self.centralwidget)
        self.centralLayout.setObjectName(u"centralLayout")
        self.centralLayout.setContentsMargins(0, 0, 0, 0)
        self.tabWidget = QTabWidget(self.centralwidget)
        self.tabWidget.setObjectName(u"tabWidget")

        self.centralLayout.addWidget(self.tabWidget)

        MainWindow.setCentralWidget(self.centralwidget)
        self.entitiesDock = QDockWidget(MainWindow)
        self.entitiesDock.setObjectName(u"entitiesDock")
        self.entitiesDock.setMinimumSize(QSize(200, 80))
        self.entitiesDockContents = QWidget()
        self.entitiesDockContents.setObjectName(u"entitiesDockContents")
        self.entitiesDock.setWidget(self.entitiesDockContents)
        MainWindow.addDockWidget(Qt.DockWidgetArea.RightDockWidgetArea, self.entitiesDock)
        self.propertiesDock = QDockWidget(MainWindow)
        self.propertiesDock.setObjectName(u"propertiesDock")
        self.propertiesDock.setMinimumSize(QSize(200, 80))
        self.propertiesDockContents = QWidget()
        self.propertiesDockContents.setObjectName(u"propertiesDockContents")
        self.propertiesDock.setWidget(self.propertiesDockContents)
        MainWindow.addDockWidget(Qt.DockWidgetArea.LeftDockWidgetArea, self.propertiesDock)
        self.menubar = QMenuBar(MainWindow)
        self.menubar.setObjectName(u"menubar")
        self.menubar.setGeometry(QRect(0, 0, 1057, 22))
        self.menuFile = QMenu(self.menubar)
        self.menuFile.setObjectName(u"menuFile")
        self.menuEdit = QMenu(self.menubar)
        self.menuEdit.setObjectName(u"menuEdit")
        self.menuView = QMenu(self.menubar)
        self.menuView.setObjectName(u"menuView")
        self.menuHelp = QMenu(self.menubar)
        self.menuHelp.setObjectName(u"menuHelp")
        MainWindow.setMenuBar(self.menubar)
        self.statusbar = QStatusBar(MainWindow)
        self.statusbar.setObjectName(u"statusbar")
        MainWindow.setStatusBar(self.statusbar)

        self.menubar.addAction(self.menuFile.menuAction())
        self.menubar.addAction(self.menuEdit.menuAction())
        self.menubar.addAction(self.menuView.menuAction())
        self.menubar.addAction(self.menuHelp.menuAction())
        self.menuFile.addAction(self.actionNew)
        self.menuFile.addAction(self.actionOpen)
        self.menuFile.addSeparator()
        self.menuFile.addAction(self.actionRecent_Files)
        self.menuFile.addSeparator()
        self.menuFile.addAction(self.actionSave)
        self.menuFile.addAction(self.actionSave_As)
        self.menuFile.addSeparator()
        self.menuFile.addAction(self.actionExit)
        self.menuEdit.addAction(self.actionUndo)
        self.menuEdit.addAction(self.actionRedo)
        self.menuEdit.addSeparator()
        self.menuEdit.addAction(self.actionCut)
        self.menuEdit.addAction(self.actionCopy)
        self.menuEdit.addAction(self.actionPaste)
        self.menuEdit.addSeparator()
        self.menuEdit.addAction(self.actionSettings)
        self.menuView.addAction(self.actionShow_Properties_Panel)
        self.menuView.addAction(self.actionShow_Entities_Panel)
        self.menuView.addSeparator()
        self.menuView.addAction(self.actionCollapse_Ribbon)
        self.menuHelp.addAction(self.actionAbout_TankalaLabs)
        self.menuHelp.addSeparator()
        self.menuHelp.addAction(self.actionHelp_Manual)

        self.retranslateUi(MainWindow)

        self.tabWidget.setCurrentIndex(0)


        QMetaObject.connectSlotsByName(MainWindow)
    # setupUi

    def retranslateUi(self, MainWindow):
        MainWindow.setWindowTitle(QCoreApplication.translate("MainWindow", u"MainWindow", None))
        self.actionNew.setText(QCoreApplication.translate("MainWindow", u"New", None))
        self.actionOpen.setText(QCoreApplication.translate("MainWindow", u"Open", None))
        self.actionRecent_Files.setText(QCoreApplication.translate("MainWindow", u"Recent Files", None))
        self.actionSave.setText(QCoreApplication.translate("MainWindow", u"Save", None))
        self.actionSave_As.setText(QCoreApplication.translate("MainWindow", u"Save As", None))
        self.actionExit.setText(QCoreApplication.translate("MainWindow", u"Exit", None))
        self.actionUndo.setText(QCoreApplication.translate("MainWindow", u"Undo", None))
        self.actionRedo.setText(QCoreApplication.translate("MainWindow", u"Redo", None))
        self.actionCut.setText(QCoreApplication.translate("MainWindow", u"Cut", None))
        self.actionCopy.setText(QCoreApplication.translate("MainWindow", u"Copy", None))
        self.actionPaste.setText(QCoreApplication.translate("MainWindow", u"Paste", None))
        self.actionSettings.setText(QCoreApplication.translate("MainWindow", u"Settings", None))
        self.actionShow_Properties_Panel.setText(QCoreApplication.translate("MainWindow", u"Show Properties Panel", None))
        self.actionShow_Entities_Panel.setText(QCoreApplication.translate("MainWindow", u"Show Entities Panel", None))
        self.actionCollapse_Ribbon.setText(QCoreApplication.translate("MainWindow", u"Collapse Ribbon", None))
        self.actionAbout_TankalaLabs.setText(QCoreApplication.translate("MainWindow", u"About TankalaLabs", None))
        self.actionHelp_Manual.setText(QCoreApplication.translate("MainWindow", u"Help Manual", None))
        self.entitiesDock.setWindowTitle(QCoreApplication.translate("MainWindow", u"Entities", None))
        self.propertiesDock.setWindowTitle(QCoreApplication.translate("MainWindow", u"Properties", None))
        self.menuFile.setTitle(QCoreApplication.translate("MainWindow", u"File", None))
        self.menuEdit.setTitle(QCoreApplication.translate("MainWindow", u"Edit", None))
        self.menuView.setTitle(QCoreApplication.translate("MainWindow", u"View", None))
        self.menuHelp.setTitle(QCoreApplication.translate("MainWindow", u"Help", None))
    # retranslateUi

