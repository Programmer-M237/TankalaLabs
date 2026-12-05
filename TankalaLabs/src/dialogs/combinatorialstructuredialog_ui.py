# -*- coding: utf-8 -*-

################################################################################
## Form generated from reading UI file 'combinatorialstructuredialog.ui'
##
## Created by: Qt User Interface Compiler version 6.10.1
##
## WARNING! All changes made in this file will be lost when recompiling UI file!
################################################################################

from PySide6.QtCore import (QCoreApplication, QDate, QDateTime, QLocale,
    QMetaObject, QObject, QPoint, QRect,
    QSize, QTime, QUrl, Qt)
from PySide6.QtGui import (QBrush, QColor, QConicalGradient, QCursor,
    QFont, QFontDatabase, QGradient, QIcon,
    QImage, QKeySequence, QLinearGradient, QPainter,
    QPalette, QPixmap, QRadialGradient, QTransform)
from PySide6.QtWidgets import (QApplication, QDialog, QHBoxLayout, QHeaderView,
    QLabel, QLineEdit, QSizePolicy, QStackedWidget,
    QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget)

class Ui_CombinatorialStructureDialog(object):
    def setupUi(self, CombinatorialStructureDialog):
        if not CombinatorialStructureDialog.objectName():
            CombinatorialStructureDialog.setObjectName(u"CombinatorialStructureDialog")
        CombinatorialStructureDialog.resize(1057, 785)
        self.horizontalLayout = QHBoxLayout(CombinatorialStructureDialog)
        self.horizontalLayout.setSpacing(0)
        self.horizontalLayout.setObjectName(u"horizontalLayout")
        self.horizontalLayout.setContentsMargins(0, 0, 0, 0)
        self.sidebar = QWidget(CombinatorialStructureDialog)
        self.sidebar.setObjectName(u"sidebar")
        sizePolicy = QSizePolicy(QSizePolicy.Policy.Fixed, QSizePolicy.Policy.Expanding)
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.sidebar.sizePolicy().hasHeightForWidth())
        self.sidebar.setSizePolicy(sizePolicy)
        self.sidebarLayout = QVBoxLayout(self.sidebar)
        self.sidebarLayout.setSpacing(12)
        self.sidebarLayout.setObjectName(u"sidebarLayout")
        self.sidebarLayout.setContentsMargins(12, 20, 12, 12)
        self.heading = QLabel(self.sidebar)
        self.heading.setObjectName(u"heading")

        self.sidebarLayout.addWidget(self.heading)

        self.search = QLineEdit(self.sidebar)
        self.search.setObjectName(u"search")

        self.sidebarLayout.addWidget(self.search)

        self.typeTree = QTreeWidget(self.sidebar)
        __qtreewidgetitem = QTreeWidgetItem()
        __qtreewidgetitem.setText(0, u"1");
        self.typeTree.setHeaderItem(__qtreewidgetitem)
        self.typeTree.setObjectName(u"typeTree")
        self.typeTree.setHeaderHidden(True)

        self.sidebarLayout.addWidget(self.typeTree)


        self.horizontalLayout.addWidget(self.sidebar)

        self.pages = QStackedWidget(CombinatorialStructureDialog)
        self.pages.setObjectName(u"pages")
        sizePolicy1 = QSizePolicy(QSizePolicy.Policy.Expanding, QSizePolicy.Policy.Expanding)
        sizePolicy1.setHorizontalStretch(0)
        sizePolicy1.setVerticalStretch(0)
        sizePolicy1.setHeightForWidth(self.pages.sizePolicy().hasHeightForWidth())
        self.pages.setSizePolicy(sizePolicy1)

        self.horizontalLayout.addWidget(self.pages)


        self.retranslateUi(CombinatorialStructureDialog)

        QMetaObject.connectSlotsByName(CombinatorialStructureDialog)
    # setupUi

    def retranslateUi(self, CombinatorialStructureDialog):
        CombinatorialStructureDialog.setWindowTitle(QCoreApplication.translate("CombinatorialStructureDialog", u"Create Combinatorial Structure", None))
        self.heading.setText(QCoreApplication.translate("CombinatorialStructureDialog", u"Select Type", None))
        self.search.setPlaceholderText(QCoreApplication.translate("CombinatorialStructureDialog", u"Search combinatorial structure...", None))
    # retranslateUi

