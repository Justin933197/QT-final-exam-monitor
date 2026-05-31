/********************************************************************************
** Form generated from reading UI file 'choosewindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHOOSEWINDOW_H
#define UI_CHOOSEWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChooseWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QPushButton *EasyButton;
    QPushButton *MiddleButton;
    QPushButton *HardButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *ChooseWindow)
    {
        if (ChooseWindow->objectName().isEmpty())
            ChooseWindow->setObjectName("ChooseWindow");
        ChooseWindow->resize(800, 600);
        centralwidget = new QWidget(ChooseWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        EasyButton = new QPushButton(centralwidget);
        EasyButton->setObjectName("EasyButton");
        EasyButton->setMinimumSize(QSize(0, 50));
        EasyButton->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        verticalLayout->addWidget(EasyButton);

        MiddleButton = new QPushButton(centralwidget);
        MiddleButton->setObjectName("MiddleButton");
        MiddleButton->setMinimumSize(QSize(0, 50));
        MiddleButton->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        verticalLayout->addWidget(MiddleButton);

        HardButton = new QPushButton(centralwidget);
        HardButton->setObjectName("HardButton");
        HardButton->setMinimumSize(QSize(0, 50));
        HardButton->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        verticalLayout->addWidget(HardButton);

        ChooseWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(ChooseWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 18));
        ChooseWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(ChooseWindow);
        statusbar->setObjectName("statusbar");
        ChooseWindow->setStatusBar(statusbar);

        retranslateUi(ChooseWindow);

        QMetaObject::connectSlotsByName(ChooseWindow);
    } // setupUi

    void retranslateUi(QMainWindow *ChooseWindow)
    {
        ChooseWindow->setWindowTitle(QCoreApplication::translate("ChooseWindow", "MainWindow", nullptr));
        EasyButton->setText(QCoreApplication::translate("ChooseWindow", "\347\256\200\345\215\225\346\250\241\345\274\217", nullptr));
        MiddleButton->setText(QCoreApplication::translate("ChooseWindow", "\344\270\255\347\255\211\346\250\241\345\274\217", nullptr));
        HardButton->setText(QCoreApplication::translate("ChooseWindow", "\345\233\260\351\232\276\346\250\241\345\274\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChooseWindow: public Ui_ChooseWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHOOSEWINDOW_H
