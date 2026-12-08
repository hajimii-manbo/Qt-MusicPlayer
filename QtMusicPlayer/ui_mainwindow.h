/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QLabel *songNameLabel;
    QLabel *singerLabel;
    QLabel *currentLyricLabel;
    QLabel *previousLyricLabel;
    QLabel *nextLyricLabel;
    QSlider *progressSlider;
    QLabel *currentTimeLabel;
    QLabel *totalTimeLabel;
    QPushButton *backBtn;
    QPushButton *playBtn;
    QPushButton *nextBtn;
    QSlider *volumeSlider;
    QPushButton *listBtn;
    QPushButton *exitBtn;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1000, 600);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        songNameLabel = new QLabel(centralWidget);
        songNameLabel->setObjectName(QString::fromUtf8("songNameLabel"));
        songNameLabel->setGeometry(QRect(480, 10, 171, 41));
        singerLabel = new QLabel(centralWidget);
        singerLabel->setObjectName(QString::fromUtf8("singerLabel"));
        singerLabel->setGeometry(QRect(490, 60, 151, 31));
        currentLyricLabel = new QLabel(centralWidget);
        currentLyricLabel->setObjectName(QString::fromUtf8("currentLyricLabel"));
        currentLyricLabel->setGeometry(QRect(190, 190, 601, 61));
        previousLyricLabel = new QLabel(centralWidget);
        previousLyricLabel->setObjectName(QString::fromUtf8("previousLyricLabel"));
        previousLyricLabel->setGeometry(QRect(330, 130, 441, 41));
        nextLyricLabel = new QLabel(centralWidget);
        nextLyricLabel->setObjectName(QString::fromUtf8("nextLyricLabel"));
        nextLyricLabel->setGeometry(QRect(320, 270, 421, 61));
        progressSlider = new QSlider(centralWidget);
        progressSlider->setObjectName(QString::fromUtf8("progressSlider"));
        progressSlider->setGeometry(QRect(230, 380, 461, 31));
        progressSlider->setOrientation(Qt::Horizontal);
        currentTimeLabel = new QLabel(centralWidget);
        currentTimeLabel->setObjectName(QString::fromUtf8("currentTimeLabel"));
        currentTimeLabel->setGeometry(QRect(60, 380, 61, 21));
        totalTimeLabel = new QLabel(centralWidget);
        totalTimeLabel->setObjectName(QString::fromUtf8("totalTimeLabel"));
        totalTimeLabel->setGeometry(QRect(760, 380, 51, 21));
        backBtn = new QPushButton(centralWidget);
        backBtn->setObjectName(QString::fromUtf8("backBtn"));
        backBtn->setGeometry(QRect(250, 490, 101, 41));
        playBtn = new QPushButton(centralWidget);
        playBtn->setObjectName(QString::fromUtf8("playBtn"));
        playBtn->setGeometry(QRect(410, 490, 121, 41));
        nextBtn = new QPushButton(centralWidget);
        nextBtn->setObjectName(QString::fromUtf8("nextBtn"));
        nextBtn->setGeometry(QRect(600, 490, 121, 41));
        volumeSlider = new QSlider(centralWidget);
        volumeSlider->setObjectName(QString::fromUtf8("volumeSlider"));
        volumeSlider->setGeometry(QRect(950, 330, 16, 160));
        volumeSlider->setOrientation(Qt::Vertical);
        listBtn = new QPushButton(centralWidget);
        listBtn->setObjectName(QString::fromUtf8("listBtn"));
        listBtn->setGeometry(QRect(40, 490, 101, 41));
        exitBtn = new QPushButton(centralWidget);
        exitBtn->setObjectName(QString::fromUtf8("exitBtn"));
        exitBtn->setGeometry(QRect(830, 20, 121, 41));
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1000, 17));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        songNameLabel->setText(QApplication::translate("MainWindow", "\346\255\214\346\233\262\345\220\215", nullptr));
        singerLabel->setText(QApplication::translate("MainWindow", "\346\255\214\346\211\213", nullptr));
        currentLyricLabel->setText(QApplication::translate("MainWindow", "\345\275\223\345\211\215\346\255\214\350\257\215", nullptr));
        previousLyricLabel->setText(QApplication::translate("MainWindow", "\344\270\212\344\270\200\345\217\245\346\255\214\350\257\215", nullptr));
        nextLyricLabel->setText(QApplication::translate("MainWindow", "\344\270\213\344\270\200\345\217\245\346\255\214\350\257\215", nullptr));
        currentTimeLabel->setText(QApplication::translate("MainWindow", "00:00", nullptr));
        totalTimeLabel->setText(QApplication::translate("MainWindow", "03:30", nullptr));
        backBtn->setText(QApplication::translate("MainWindow", "\344\270\212\344\270\200\346\233\262", nullptr));
        playBtn->setText(QApplication::translate("MainWindow", "\346\222\255\346\224\276/\346\232\202\345\201\234", nullptr));
        nextBtn->setText(QApplication::translate("MainWindow", "\344\270\213\344\270\200\346\233\262", nullptr));
        listBtn->setText(QApplication::translate("MainWindow", "\346\255\214\350\257\215\345\210\227\350\241\250", nullptr));
        exitBtn->setText(QApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
