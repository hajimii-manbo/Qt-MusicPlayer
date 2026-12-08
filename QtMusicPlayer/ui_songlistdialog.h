/********************************************************************************
** Form generated from reading UI file 'songlistdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SONGLISTDIALOG_H
#define UI_SONGLISTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_SongListDialog
{
public:
    QLabel *titleLabel;
    QListWidget *songListWidget;
    QPushButton *closeBtn;

    void setupUi(QDialog *SongListDialog)
    {
        if (SongListDialog->objectName().isEmpty())
            SongListDialog->setObjectName(QString::fromUtf8("SongListDialog"));
        SongListDialog->resize(400, 300);
        titleLabel = new QLabel(SongListDialog);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setGeometry(QRect(200, 10, 101, 31));
        songListWidget = new QListWidget(SongListDialog);
        songListWidget->setObjectName(QString::fromUtf8("songListWidget"));
        songListWidget->setGeometry(QRect(100, 50, 261, 201));
        closeBtn = new QPushButton(SongListDialog);
        closeBtn->setObjectName(QString::fromUtf8("closeBtn"));
        closeBtn->setGeometry(QRect(200, 270, 101, 31));

        retranslateUi(SongListDialog);

        QMetaObject::connectSlotsByName(SongListDialog);
    } // setupUi

    void retranslateUi(QDialog *SongListDialog)
    {
        SongListDialog->setWindowTitle(QApplication::translate("SongListDialog", "Dialog", nullptr));
        titleLabel->setText(QApplication::translate("SongListDialog", "\346\255\214\346\233\262\345\210\227\350\241\250", nullptr));
        closeBtn->setText(QApplication::translate("SongListDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SongListDialog: public Ui_SongListDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SONGLISTDIALOG_H
