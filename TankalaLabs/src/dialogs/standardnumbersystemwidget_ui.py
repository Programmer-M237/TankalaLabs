# -*- coding: utf-8 -*-

################################################################################
## Form generated from reading UI file 'standardnumbersystemwidget.ui'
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
from PySide6.QtWidgets import (QApplication, QCheckBox, QFrame, QGroupBox,
    QHBoxLayout, QLabel, QLineEdit, QListWidget,
    QListWidgetItem, QPushButton, QScrollArea, QSizePolicy,
    QSpacerItem, QSpinBox, QStackedWidget, QVBoxLayout,
    QWidget)

class Ui_StandardNumberSystemWidget(object):
    def setupUi(self, StandardNumberSystemWidget):
        if not StandardNumberSystemWidget.objectName():
            StandardNumberSystemWidget.setObjectName(u"StandardNumberSystemWidget")
        StandardNumberSystemWidget.resize(1020, 720)
        self.verticalLayout = QVBoxLayout(StandardNumberSystemWidget)
        self.verticalLayout.setObjectName(u"verticalLayout")
        self.frame = QFrame(StandardNumberSystemWidget)
        self.frame.setObjectName(u"frame")
        sizePolicy = QSizePolicy(QSizePolicy.Policy.Preferred, QSizePolicy.Policy.Fixed)
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.frame.sizePolicy().hasHeightForWidth())
        self.frame.setSizePolicy(sizePolicy)
        self.frame.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout = QHBoxLayout(self.frame)
        self.horizontalLayout.setSpacing(0)
        self.horizontalLayout.setObjectName(u"horizontalLayout")
        self.horizontalLayout.setContentsMargins(0, 0, 0, 0)
        self.label = QLabel(self.frame)
        self.label.setObjectName(u"label")
        sizePolicy1 = QSizePolicy(QSizePolicy.Policy.Fixed, QSizePolicy.Policy.Preferred)
        sizePolicy1.setHorizontalStretch(0)
        sizePolicy1.setVerticalStretch(0)
        sizePolicy1.setHeightForWidth(self.label.sizePolicy().hasHeightForWidth())
        self.label.setSizePolicy(sizePolicy1)
        self.label.setStyleSheet(u"font-weight: bold;")

        self.horizontalLayout.addWidget(self.label, 0, Qt.AlignmentFlag.AlignLeft|Qt.AlignmentFlag.AlignTop)

        self.checkBox = QCheckBox(self.frame)
        self.checkBox.setObjectName(u"checkBox")
        self.checkBox.setStyleSheet(u"font-weight: bold;")

        self.horizontalLayout.addWidget(self.checkBox, 0, Qt.AlignmentFlag.AlignHCenter|Qt.AlignmentFlag.AlignTop)


        self.verticalLayout.addWidget(self.frame)

        self.frame_2 = QFrame(StandardNumberSystemWidget)
        self.frame_2.setObjectName(u"frame_2")
        self.frame_2.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame_2.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout_2 = QHBoxLayout(self.frame_2)
        self.horizontalLayout_2.setSpacing(0)
        self.horizontalLayout_2.setObjectName(u"horizontalLayout_2")
        self.horizontalLayout_2.setContentsMargins(0, 0, 0, 0)
        self.listWidget = QListWidget(self.frame_2)
        self.listWidget.setObjectName(u"listWidget")
        sizePolicy2 = QSizePolicy(QSizePolicy.Policy.Fixed, QSizePolicy.Policy.Expanding)
        sizePolicy2.setHorizontalStretch(0)
        sizePolicy2.setVerticalStretch(0)
        sizePolicy2.setHeightForWidth(self.listWidget.sizePolicy().hasHeightForWidth())
        self.listWidget.setSizePolicy(sizePolicy2)
        self.listWidget.setMinimumSize(QSize(200, 0))
        self.listWidget.setMaximumSize(QSize(200, 16777215))

        self.horizontalLayout_2.addWidget(self.listWidget)

        self.stackedWidget = QStackedWidget(self.frame_2)
        self.stackedWidget.setObjectName(u"stackedWidget")
        sizePolicy3 = QSizePolicy(QSizePolicy.Policy.Preferred, QSizePolicy.Policy.Preferred)
        sizePolicy3.setHorizontalStretch(0)
        sizePolicy3.setVerticalStretch(0)
        sizePolicy3.setHeightForWidth(self.stackedWidget.sizePolicy().hasHeightForWidth())
        self.stackedWidget.setSizePolicy(sizePolicy3)
        self.Identity = QWidget()
        self.Identity.setObjectName(u"Identity")
        self.verticalLayout_2 = QVBoxLayout(self.Identity)
        self.verticalLayout_2.setObjectName(u"verticalLayout_2")
        self.label_2 = QLabel(self.Identity)
        self.label_2.setObjectName(u"label_2")
        sizePolicy.setHeightForWidth(self.label_2.sizePolicy().hasHeightForWidth())
        self.label_2.setSizePolicy(sizePolicy)
        self.label_2.setStyleSheet(u"font-weight: bold;\n"
"font-size: 20px;")

        self.verticalLayout_2.addWidget(self.label_2)

        self.line = QFrame(self.Identity)
        self.line.setObjectName(u"line")
        self.line.setFrameShape(QFrame.Shape.HLine)
        self.line.setFrameShadow(QFrame.Shadow.Sunken)

        self.verticalLayout_2.addWidget(self.line)

        self.frame_3 = QFrame(self.Identity)
        self.frame_3.setObjectName(u"frame_3")
        sizePolicy.setHeightForWidth(self.frame_3.sizePolicy().hasHeightForWidth())
        self.frame_3.setSizePolicy(sizePolicy)
        self.frame_3.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame_3.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout_3 = QHBoxLayout(self.frame_3)
        self.horizontalLayout_3.setObjectName(u"horizontalLayout_3")
        self.label_3 = QLabel(self.frame_3)
        self.label_3.setObjectName(u"label_3")

        self.horizontalLayout_3.addWidget(self.label_3)

        self.lineEdit = QLineEdit(self.frame_3)
        self.lineEdit.setObjectName(u"lineEdit")

        self.horizontalLayout_3.addWidget(self.lineEdit)


        self.verticalLayout_2.addWidget(self.frame_3)

        self.label_4 = QLabel(self.Identity)
        self.label_4.setObjectName(u"label_4")
        self.label_4.setStyleSheet(u"color: red;\n"
"")

        self.verticalLayout_2.addWidget(self.label_4)

        self.verticalSpacer = QSpacerItem(20, 40, QSizePolicy.Policy.Minimum, QSizePolicy.Policy.Expanding)

        self.verticalLayout_2.addItem(self.verticalSpacer)

        self.stackedWidget.addWidget(self.Identity)
        self.Number_System = QWidget()
        self.Number_System.setObjectName(u"Number_System")
        self.verticalLayout_3 = QVBoxLayout(self.Number_System)
        self.verticalLayout_3.setObjectName(u"verticalLayout_3")
        self.label_5 = QLabel(self.Number_System)
        self.label_5.setObjectName(u"label_5")
        sizePolicy.setHeightForWidth(self.label_5.sizePolicy().hasHeightForWidth())
        self.label_5.setSizePolicy(sizePolicy)
        self.label_5.setStyleSheet(u"font-weight: bold;\n"
"font-size: 20px;")

        self.verticalLayout_3.addWidget(self.label_5)

        self.line_2 = QFrame(self.Number_System)
        self.line_2.setObjectName(u"line_2")
        self.line_2.setFrameShape(QFrame.Shape.HLine)
        self.line_2.setFrameShadow(QFrame.Shadow.Sunken)

        self.verticalLayout_3.addWidget(self.line_2)

        self.frame_4 = QFrame(self.Number_System)
        self.frame_4.setObjectName(u"frame_4")
        self.frame_4.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame_4.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout_4 = QHBoxLayout(self.frame_4)
        self.horizontalLayout_4.setObjectName(u"horizontalLayout_4")
        self.horizontalLayout_4.setContentsMargins(0, 0, 0, 0)
        self.label_6 = QLabel(self.frame_4)
        self.label_6.setObjectName(u"label_6")
        sizePolicy4 = QSizePolicy(QSizePolicy.Policy.Fixed, QSizePolicy.Policy.Fixed)
        sizePolicy4.setHorizontalStretch(0)
        sizePolicy4.setVerticalStretch(0)
        sizePolicy4.setHeightForWidth(self.label_6.sizePolicy().hasHeightForWidth())
        self.label_6.setSizePolicy(sizePolicy4)

        self.horizontalLayout_4.addWidget(self.label_6)

        self.spinBox = QSpinBox(self.frame_4)
        self.spinBox.setObjectName(u"spinBox")

        self.horizontalLayout_4.addWidget(self.spinBox)


        self.verticalLayout_3.addWidget(self.frame_4)

        self.radixBasesGroupBox = QGroupBox(self.Number_System)
        self.radixBasesGroupBox.setObjectName(u"radixBasesGroupBox")
        self.verticalLayoutRadixBases = QVBoxLayout(self.radixBasesGroupBox)
        self.verticalLayoutRadixBases.setObjectName(u"verticalLayoutRadixBases")
        self.horizontalLayoutRadixCount = QHBoxLayout()
        self.horizontalLayoutRadixCount.setObjectName(u"horizontalLayoutRadixCount")
        self.radixCountLabel = QLabel(self.radixBasesGroupBox)
        self.radixCountLabel.setObjectName(u"radixCountLabel")

        self.horizontalLayoutRadixCount.addWidget(self.radixCountLabel)

        self.radixCountSpinBox = QSpinBox(self.radixBasesGroupBox)
        self.radixCountSpinBox.setObjectName(u"radixCountSpinBox")
        self.radixCountSpinBox.setMinimum(1)
        self.radixCountSpinBox.setMaximum(1000)
        self.radixCountSpinBox.setValue(3)

        self.horizontalLayoutRadixCount.addWidget(self.radixCountSpinBox)

        self.horizontalSpacerRadixCount = QSpacerItem(40, 20, QSizePolicy.Policy.Expanding, QSizePolicy.Policy.Minimum)

        self.horizontalLayoutRadixCount.addItem(self.horizontalSpacerRadixCount)


        self.verticalLayoutRadixBases.addLayout(self.horizontalLayoutRadixCount)

        self.radixBasesScrollArea = QScrollArea(self.radixBasesGroupBox)
        self.radixBasesScrollArea.setObjectName(u"radixBasesScrollArea")
        self.radixBasesScrollArea.setWidgetResizable(True)
        self.radixBasesScrollArea.setMinimumHeight(120)
        self.radixBasesScrollArea.setMaximumHeight(220)
        self.radixBasesContainer = QWidget()
        self.radixBasesContainer.setObjectName(u"radixBasesContainer")
        self.radixBasesContainer.setGeometry(QRect(0, 0, 600, 120))
        self.radixBasesRowsLayout = QVBoxLayout(self.radixBasesContainer)
        self.radixBasesRowsLayout.setObjectName(u"radixBasesRowsLayout")
        self.radixBasesRowsLayout.setContentsMargins(0, 0, 0, 0)
        self.radixBasesScrollArea.setWidget(self.radixBasesContainer)

        self.verticalLayoutRadixBases.addWidget(self.radixBasesScrollArea)


        self.verticalLayout_3.addWidget(self.radixBasesGroupBox)

        self.frame_5 = QFrame(self.Number_System)
        self.frame_5.setObjectName(u"frame_5")
        self.frame_5.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame_5.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout_5 = QHBoxLayout(self.frame_5)
        self.horizontalLayout_5.setObjectName(u"horizontalLayout_5")
        self.horizontalLayout_5.setContentsMargins(0, 0, 0, 0)
        self.label_7 = QLabel(self.frame_5)
        self.label_7.setObjectName(u"label_7")
        sizePolicy4.setHeightForWidth(self.label_7.sizePolicy().hasHeightForWidth())
        self.label_7.setSizePolicy(sizePolicy4)

        self.horizontalLayout_5.addWidget(self.label_7)

        self.spinBox_2 = QSpinBox(self.frame_5)
        self.spinBox_2.setObjectName(u"spinBox_2")

        self.horizontalLayout_5.addWidget(self.spinBox_2)


        self.verticalLayout_3.addWidget(self.frame_5)

        self.groupBox = QGroupBox(self.Number_System)
        self.groupBox.setObjectName(u"groupBox")
        self.verticalLayout_4 = QVBoxLayout(self.groupBox)
        self.verticalLayout_4.setObjectName(u"verticalLayout_4")
        self.checkBox_2 = QCheckBox(self.groupBox)
        self.checkBox_2.setObjectName(u"checkBox_2")

        self.verticalLayout_4.addWidget(self.checkBox_2)

        self.frame_6 = QFrame(self.groupBox)
        self.frame_6.setObjectName(u"frame_6")
        self.frame_6.setFrameShape(QFrame.Shape.StyledPanel)
        self.frame_6.setFrameShadow(QFrame.Shadow.Raised)
        self.horizontalLayout_6 = QHBoxLayout(self.frame_6)
        self.horizontalLayout_6.setObjectName(u"horizontalLayout_6")
        self.horizontalLayout_6.setContentsMargins(0, 0, 0, 0)
        self.label_8 = QLabel(self.frame_6)
        self.label_8.setObjectName(u"label_8")
        sizePolicy4.setHeightForWidth(self.label_8.sizePolicy().hasHeightForWidth())
        self.label_8.setSizePolicy(sizePolicy4)

        self.horizontalLayout_6.addWidget(self.label_8)

        self.spinBox_3 = QSpinBox(self.frame_6)
        self.spinBox_3.setObjectName(u"spinBox_3")

        self.horizontalLayout_6.addWidget(self.spinBox_3)


        self.verticalLayout_4.addWidget(self.frame_6)


        self.verticalLayout_3.addWidget(self.groupBox)

        self.verticalSpacer_2 = QSpacerItem(20, 40, QSizePolicy.Policy.Minimum, QSizePolicy.Policy.Expanding)

        self.verticalLayout_3.addItem(self.verticalSpacer_2)

        self.label_9 = QLabel(self.Number_System)
        self.label_9.setObjectName(u"label_9")
        self.label_9.setStyleSheet(u"color: blue;\n"
"font-style: italic;")

        self.verticalLayout_3.addWidget(self.label_9)

        self.stackedWidget.addWidget(self.Number_System)

        self.horizontalLayout_2.addWidget(self.stackedWidget)


        self.verticalLayout.addWidget(self.frame_2)

        self.pushButton = QPushButton(StandardNumberSystemWidget)
        self.pushButton.setObjectName(u"pushButton")

        self.verticalLayout.addWidget(self.pushButton, 0, Qt.AlignmentFlag.AlignRight)


        self.retranslateUi(StandardNumberSystemWidget)

        self.stackedWidget.setCurrentIndex(1)


        QMetaObject.connectSlotsByName(StandardNumberSystemWidget)
    # setupUi

    def retranslateUi(self, StandardNumberSystemWidget):
        self.label.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Selection ID: 01", None))
        self.checkBox.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Make this object Functional", None))
        self.label_2.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Object Name", None))
        self.label_3.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Name", None))
        self.lineEdit.setPlaceholderText(QCoreApplication.translate("StandardNumberSystemWidget", u"Enter object name...", None))
        self.label_4.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Invalid Name or An object with the name already exists", None))
        self.label_5.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Number System", None))
        self.label_6.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Number System Base", None))
        self.radixBasesGroupBox.setTitle(QCoreApplication.translate("StandardNumberSystemWidget", u"Radix base numbers", None))
        self.radixCountLabel.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Number of radix base numbers", None))
        self.label_7.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Number of Digits", None))
        self.groupBox.setTitle(QCoreApplication.translate("StandardNumberSystemWidget", u"Fractional Point", None))
        self.checkBox_2.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Fractional Point", None))
        self.label_8.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Number of Digits after Fractional Point", None))
        self.label_9.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Every form out a number system is of an integer datatype", None))
        self.pushButton.setText(QCoreApplication.translate("StandardNumberSystemWidget", u"Create Number System", None))
        pass
    # retranslateUi

