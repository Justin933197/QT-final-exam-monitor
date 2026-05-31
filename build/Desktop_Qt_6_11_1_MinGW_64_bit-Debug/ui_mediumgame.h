/********************************************************************************
** Form generated from reading UI file 'mediumgame.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MEDIUMGAME_H
#define UI_MEDIUMGAME_H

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

class Ui_MediumGame
{
public:
    QWidget *GameArea;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *review1_6;
    QProgressBar *subject1_6;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *review2;
    QProgressBar *subject2;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *review3;
    QProgressBar *subject3;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *review4;
    QProgressBar *subject4;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *review5;
    QProgressBar *subject5;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *review6;
    QProgressBar *subject6;
    QWidget *luck_and_mood;
    QProgressBar *lucky_value;
    QLabel *luck;
    QProgressBar *mood_value;
    QLabel *mood;
    QWidget *widget;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QProgressBar *TimeLine;
    QLabel *Time;
    QWidget *widget_3;

    void setupUi(QDialog *MediumGame)
    {
        if (MediumGame->objectName().isEmpty())
            MediumGame->setObjectName("MediumGame");
        MediumGame->resize(890, 785);
        GameArea = new QWidget(MediumGame);
        GameArea->setObjectName("GameArea");
        GameArea->setGeometry(QRect(0, 90, 621, 581));
        GameArea->setStyleSheet(QString::fromUtf8("background-color: rgb(85, 170, 255);\n"
""));
        verticalLayout = new QVBoxLayout(GameArea);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        review1_6 = new QPushButton(GameArea);
        review1_6->setObjectName("review1_6");
        review1_6->setMinimumSize(QSize(0, 51));
        review1_6->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_6->addWidget(review1_6);

        subject1_6 = new QProgressBar(GameArea);
        subject1_6->setObjectName("subject1_6");
        subject1_6->setMinimumSize(QSize(0, 31));
        subject1_6->setValue(24);

        horizontalLayout_6->addWidget(subject1_6);


        verticalLayout->addLayout(horizontalLayout_6);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        review2 = new QPushButton(GameArea);
        review2->setObjectName("review2");
        review2->setMinimumSize(QSize(0, 51));
        review2->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_2->addWidget(review2);

        subject2 = new QProgressBar(GameArea);
        subject2->setObjectName("subject2");
        subject2->setMinimumSize(QSize(0, 31));
        subject2->setValue(24);

        horizontalLayout_2->addWidget(subject2);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        review3 = new QPushButton(GameArea);
        review3->setObjectName("review3");
        review3->setMinimumSize(QSize(0, 51));
        review3->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_3->addWidget(review3);

        subject3 = new QProgressBar(GameArea);
        subject3->setObjectName("subject3");
        subject3->setMinimumSize(QSize(0, 31));
        subject3->setValue(24);

        horizontalLayout_3->addWidget(subject3);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        review4 = new QPushButton(GameArea);
        review4->setObjectName("review4");
        review4->setMinimumSize(QSize(0, 51));
        review4->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_5->addWidget(review4);

        subject4 = new QProgressBar(GameArea);
        subject4->setObjectName("subject4");
        subject4->setMinimumSize(QSize(0, 31));
        subject4->setValue(24);

        horizontalLayout_5->addWidget(subject4);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        review5 = new QPushButton(GameArea);
        review5->setObjectName("review5");
        review5->setMinimumSize(QSize(0, 51));
        review5->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_4->addWidget(review5);

        subject5 = new QProgressBar(GameArea);
        subject5->setObjectName("subject5");
        subject5->setMinimumSize(QSize(0, 31));
        subject5->setValue(24);

        horizontalLayout_4->addWidget(subject5);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        review6 = new QPushButton(GameArea);
        review6->setObjectName("review6");
        review6->setMinimumSize(QSize(0, 51));
        review6->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_7->addWidget(review6);

        subject6 = new QProgressBar(GameArea);
        subject6->setObjectName("subject6");
        subject6->setMinimumSize(QSize(0, 31));
        subject6->setValue(24);

        horizontalLayout_7->addWidget(subject6);


        verticalLayout->addLayout(horizontalLayout_7);

        luck_and_mood = new QWidget(MediumGame);
        luck_and_mood->setObjectName("luck_and_mood");
        luck_and_mood->setGeometry(QRect(-1, 670, 888, 101));
        luck_and_mood->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);\n"
"\n"
""));
        lucky_value = new QProgressBar(luck_and_mood);
        lucky_value->setObjectName("lucky_value");
        lucky_value->setGeometry(QRect(100, 10, 781, 41));
        lucky_value->setValue(50);
        luck = new QLabel(luck_and_mood);
        luck->setObjectName("luck");
        luck->setGeometry(QRect(16, 5, 81, 51));
        luck->setStyleSheet(QString::fromUtf8("font: 20pt \"MingLiU_MSCS-ExtB\";"));
        mood_value = new QProgressBar(luck_and_mood);
        mood_value->setObjectName("mood_value");
        mood_value->setGeometry(QRect(100, 61, 781, 41));
        mood_value->setValue(50);
        mood = new QLabel(luck_and_mood);
        mood->setObjectName("mood");
        mood->setGeometry(QRect(16, 50, 81, 51));
        mood->setStyleSheet(QString::fromUtf8("font: 20pt \"MingLiU_MSCS-ExtB\";"));
        widget = new QWidget(MediumGame);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(700, 470, 120, 80));
        layoutWidget = new QWidget(MediumGame);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(1, 22, 881, 71));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 16pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout->addWidget(label);

        TimeLine = new QProgressBar(layoutWidget);
        TimeLine->setObjectName("TimeLine");
        TimeLine->setMinimumSize(QSize(51, 51));
        TimeLine->setStyleSheet(QString::fromUtf8("color: rgb(0, 85, 255);"));
        TimeLine->setValue(100);
        TimeLine->setTextVisible(false);

        horizontalLayout->addWidget(TimeLine);

        Time = new QLabel(layoutWidget);
        Time->setObjectName("Time");

        horizontalLayout->addWidget(Time);

        widget_3 = new QWidget(MediumGame);
        widget_3->setObjectName("widget_3");
        widget_3->setGeometry(QRect(620, 90, 281, 581));
        widget_3->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 0);"));

        retranslateUi(MediumGame);

        QMetaObject::connectSlotsByName(MediumGame);
    } // setupUi

    void retranslateUi(QDialog *MediumGame)
    {
        MediumGame->setWindowTitle(QCoreApplication::translate("MediumGame", "Dialog", nullptr));
        review1_6->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        review2->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        review3->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        review4->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        review5->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        review6->setText(QCoreApplication::translate("MediumGame", "\345\244\215\344\271\240", nullptr));
        luck->setText(QCoreApplication::translate("MediumGame", "\345\271\270\350\277\220\345\200\274", nullptr));
        mood->setText(QCoreApplication::translate("MediumGame", "\345\277\203\346\203\205\345\200\274", nullptr));
        label->setText(QCoreApplication::translate("MediumGame", "\346\227\266\351\227\264\347\272\277", nullptr));
        Time->setText(QCoreApplication::translate("MediumGame", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MediumGame: public Ui_MediumGame {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MEDIUMGAME_H
