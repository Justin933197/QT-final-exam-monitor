/********************************************************************************
** Form generated from reading UI file 'easygame.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EASYGAME_H
#define UI_EASYGAME_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_EasyGame
{
public:
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *review1;
    QProgressBar *subject1;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *review2;
    QProgressBar *subject2;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *review3;
    QProgressBar *subject3;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *review4;
    QProgressBar *subject4;
    QWidget *luck_and_mood;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_5;
    QLabel *luck;
    QProgressBar *lucky_value;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_6;
    QLabel *mood;
    QProgressBar *mood_value;
    QWidget *widget_3;
    QWidget *layoutWidget2;
    QVBoxLayout *verticalLayout_2;
    QWidget *widget_4;
    QWidget *event1;
    QLabel *eventContent;
    QPushButton *eventButton;
    QWidget *layoutWidget3;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label;
    QProgressBar *TimeLine;
    QLabel *Time;
    QLabel *Time_2;

    void setupUi(QDialog *EasyGame)
    {
        if (EasyGame->objectName().isEmpty())
            EasyGame->setObjectName("EasyGame");
        EasyGame->resize(666, 500);
        EasyGame->setMinimumSize(QSize(500, 500));
        widget = new QWidget(EasyGame);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(20, 60, 361, 291));
        widget->setMinimumSize(QSize(0, 30));
        widget->setStyleSheet(QString::fromUtf8("background-color: rgb(85, 170, 255);"));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        review1 = new QPushButton(widget);
        review1->setObjectName("review1");
        review1->setMinimumSize(QSize(0, 51));
        review1->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout->addWidget(review1);

        subject1 = new QProgressBar(widget);
        subject1->setObjectName("subject1");
        subject1->setMinimumSize(QSize(0, 31));
        subject1->setValue(24);

        horizontalLayout->addWidget(subject1);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        review2 = new QPushButton(widget);
        review2->setObjectName("review2");
        review2->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_2->addWidget(review2);

        subject2 = new QProgressBar(widget);
        subject2->setObjectName("subject2");
        subject2->setMinimumSize(QSize(0, 31));
        subject2->setValue(24);

        horizontalLayout_2->addWidget(subject2);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        review3 = new QPushButton(widget);
        review3->setObjectName("review3");
        review3->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_3->addWidget(review3);

        subject3 = new QProgressBar(widget);
        subject3->setObjectName("subject3");
        subject3->setMinimumSize(QSize(0, 31));
        subject3->setValue(24);

        horizontalLayout_3->addWidget(subject3);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        review4 = new QPushButton(widget);
        review4->setObjectName("review4");
        review4->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_4->addWidget(review4);

        subject4 = new QProgressBar(widget);
        subject4->setObjectName("subject4");
        subject4->setMinimumSize(QSize(0, 31));
        subject4->setValue(24);

        horizontalLayout_4->addWidget(subject4);


        verticalLayout->addLayout(horizontalLayout_4);

        luck_and_mood = new QWidget(EasyGame);
        luck_and_mood->setObjectName("luck_and_mood");
        luck_and_mood->setGeometry(QRect(20, 350, 611, 81));
        luck_and_mood->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);\n"
""));
        layoutWidget = new QWidget(luck_and_mood);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(10, 10, 571, 32));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        luck = new QLabel(layoutWidget);
        luck->setObjectName("luck");
        luck->setStyleSheet(QString::fromUtf8("font: 20pt \"MingLiU_MSCS-ExtB\";\n"
"color: rgb(121, 121, 121);\n"
""));

        horizontalLayout_5->addWidget(luck);

        lucky_value = new QProgressBar(layoutWidget);
        lucky_value->setObjectName("lucky_value");
        lucky_value->setValue(50);

        horizontalLayout_5->addWidget(lucky_value);

        layoutWidget1 = new QWidget(luck_and_mood);
        layoutWidget1->setObjectName("layoutWidget1");
        layoutWidget1->setGeometry(QRect(9, 40, 571, 31));
        horizontalLayout_6 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        mood = new QLabel(layoutWidget1);
        mood->setObjectName("mood");
        mood->setStyleSheet(QString::fromUtf8("font: 20pt \"MingLiU_MSCS-ExtB\";\n"
"color: rgb(121, 121, 121);"));

        horizontalLayout_6->addWidget(mood);

        mood_value = new QProgressBar(layoutWidget1);
        mood_value->setObjectName("mood_value");
        mood_value->setValue(50);

        horizontalLayout_6->addWidget(mood_value);

        widget_3 = new QWidget(EasyGame);
        widget_3->setObjectName("widget_3");
        widget_3->setGeometry(QRect(380, 60, 251, 291));
        widget_3->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 0);"));
        layoutWidget2 = new QWidget(widget_3);
        layoutWidget2->setObjectName("layoutWidget2");
        layoutWidget2->setGeometry(QRect(20, 20, 211, 251));
        verticalLayout_2 = new QVBoxLayout(layoutWidget2);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_4 = new QWidget(layoutWidget2);
        widget_4->setObjectName("widget_4");
        widget_4->setStyleSheet(QString::fromUtf8("color: rgb(54, 54, 54);"));
        event1 = new QWidget(widget_4);
        event1->setObjectName("event1");
        event1->setGeometry(QRect(10, 40, 209, 122));
        event1->setStyleSheet(QString::fromUtf8("color: rgb(54, 54, 54);"));
        eventContent = new QLabel(event1);
        eventContent->setObjectName("eventContent");
        eventContent->setGeometry(QRect(30, 20, 151, 41));
        eventButton = new QPushButton(event1);
        eventButton->setObjectName("eventButton");
        eventButton->setGeometry(QRect(30, 63, 81, 41));

        verticalLayout_2->addWidget(widget_4);

        layoutWidget3 = new QWidget(EasyGame);
        layoutWidget3->setObjectName("layoutWidget3");
        layoutWidget3->setGeometry(QRect(0, 10, 641, 53));
        horizontalLayout_7 = new QHBoxLayout(layoutWidget3);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget3);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 16pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_7->addWidget(label);

        TimeLine = new QProgressBar(layoutWidget3);
        TimeLine->setObjectName("TimeLine");
        TimeLine->setMinimumSize(QSize(51, 51));
        TimeLine->setStyleSheet(QString::fromUtf8("color: rgb(0, 85, 255);"));
        TimeLine->setValue(100);
        TimeLine->setTextVisible(false);

        horizontalLayout_7->addWidget(TimeLine);

        Time = new QLabel(layoutWidget3);
        Time->setObjectName("Time");

        horizontalLayout_7->addWidget(Time);

        Time_2 = new QLabel(EasyGame);
        Time_2->setObjectName("Time_2");
        Time_2->setGeometry(QRect(829, 220, 40, 51));

        retranslateUi(EasyGame);

        QMetaObject::connectSlotsByName(EasyGame);
    } // setupUi

    void retranslateUi(QDialog *EasyGame)
    {
        EasyGame->setWindowTitle(QCoreApplication::translate("EasyGame", "\347\256\200\345\215\225\346\250\241\345\274\217", nullptr));
        review1->setText(QCoreApplication::translate("EasyGame", "\345\244\215\344\271\240", nullptr));
        review2->setText(QCoreApplication::translate("EasyGame", "\345\244\215\344\271\240", nullptr));
        review3->setText(QCoreApplication::translate("EasyGame", "\345\244\215\344\271\240", nullptr));
        review4->setText(QCoreApplication::translate("EasyGame", "\345\244\215\344\271\240", nullptr));
        luck->setText(QCoreApplication::translate("EasyGame", "\345\271\270\350\277\220\345\200\274", nullptr));
        mood->setText(QCoreApplication::translate("EasyGame", "\345\277\203\346\203\205\345\200\274", nullptr));
        eventContent->setText(QCoreApplication::translate("EasyGame", "TextLabel", nullptr));
        eventButton->setText(QCoreApplication::translate("EasyGame", "1", nullptr));
        label->setText(QCoreApplication::translate("EasyGame", "\346\227\266\351\227\264\347\272\277", nullptr));
        Time->setText(QCoreApplication::translate("EasyGame", "TextLabel", nullptr));
        Time_2->setText(QCoreApplication::translate("EasyGame", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class EasyGame: public Ui_EasyGame {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EASYGAME_H
