/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QComboBox *portComboBox;
    QPushButton *sendButton;
    QPushButton *connectButton;
    QTextEdit *logTextEdit;
    QComboBox *deviceComboBox;
    QLabel *label;
    QLabel *label_2;
    QLabel *xLabel;
    QLabel *yLabel;
    QLabel *zLabel;
    QLabel *xData;
    QLabel *yData;
    QLabel *zData;
    QPushButton *pushButton;
    QPushButton *sensorDataButton;
    QLabel *timeLabel;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        portComboBox = new QComboBox(centralwidget);
        portComboBox->setObjectName("portComboBox");
        portComboBox->setGeometry(QRect(20, 20, 151, 51));
        sendButton = new QPushButton(centralwidget);
        sendButton->setObjectName("sendButton");
        sendButton->setGeometry(QRect(20, 170, 111, 24));
        connectButton = new QPushButton(centralwidget);
        connectButton->setObjectName("connectButton");
        connectButton->setGeometry(QRect(180, 30, 111, 24));
        logTextEdit = new QTextEdit(centralwidget);
        logTextEdit->setObjectName("logTextEdit");
        logTextEdit->setGeometry(QRect(20, 210, 321, 311));
        deviceComboBox = new QComboBox(centralwidget);
        deviceComboBox->setObjectName("deviceComboBox");
        deviceComboBox->setGeometry(QRect(20, 100, 151, 41));
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 0, 49, 16));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(20, 80, 71, 16));
        xLabel = new QLabel(centralwidget);
        xLabel->setObjectName("xLabel");
        xLabel->setGeometry(QRect(410, 250, 31, 31));
        QFont font;
        font.setPointSize(24);
        xLabel->setFont(font);
        yLabel = new QLabel(centralwidget);
        yLabel->setObjectName("yLabel");
        yLabel->setGeometry(QRect(410, 320, 41, 31));
        yLabel->setFont(font);
        zLabel = new QLabel(centralwidget);
        zLabel->setObjectName("zLabel");
        zLabel->setGeometry(QRect(410, 390, 31, 31));
        zLabel->setFont(font);
        xData = new QLabel(centralwidget);
        xData->setObjectName("xData");
        xData->setGeometry(QRect(450, 250, 300, 30));
        QFont font1;
        font1.setPointSize(18);
        xData->setFont(font1);
        yData = new QLabel(centralwidget);
        yData->setObjectName("yData");
        yData->setGeometry(QRect(450, 320, 300, 30));
        yData->setFont(font1);
        zData = new QLabel(centralwidget);
        zData->setObjectName("zData");
        zData->setGeometry(QRect(450, 390, 300, 30));
        zData->setFont(font1);
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(200, 100, 81, 24));
        sensorDataButton = new QPushButton(centralwidget);
        sensorDataButton->setObjectName("sensorDataButton");
        sensorDataButton->setGeometry(QRect(520, 180, 111, 24));
        timeLabel = new QLabel(centralwidget);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setGeometry(QRect(550, 40, 49, 16));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        sendButton->setText(QCoreApplication::translate("MainWindow", "Send", nullptr));
        connectButton->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Port List:", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Device List:", nullptr));
        xLabel->setText(QCoreApplication::translate("MainWindow", "X:", nullptr));
        yLabel->setText(QCoreApplication::translate("MainWindow", "Y:", nullptr));
        zLabel->setText(QCoreApplication::translate("MainWindow", "Z:", nullptr));
        xData->setText(QString());
        yData->setText(QString());
        zData->setText(QString());
        pushButton->setText(QCoreApplication::translate("MainWindow", "PushButton", nullptr));
        sensorDataButton->setText(QCoreApplication::translate("MainWindow", "Get Sensor Data", nullptr));
        timeLabel->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
