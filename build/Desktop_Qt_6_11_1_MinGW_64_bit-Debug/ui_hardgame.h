/********************************************************************************
** Form generated from reading UI file 'hardgame.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HARDGAME_H
#define UI_HARDGAME_H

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

class Ui_HardGame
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
    QHBoxLayout *horizontalLayout;
    QPushButton *review7;
    QProgressBar *subject7;
    QHBoxLayout *horizontalLayout_8;
    QPushButton *review8;
    QProgressBar *subject8;
    QWidget *luck_and_mood;
    QProgressBar *lucky_value;
    QLabel *luck;
    QProgressBar *mood_value;
    QLabel *mood;
    QLabel *label;
    QProgressBar *TimeLine;
    QLabel *Time;
    QWidget *widget_3;

    void setupUi(QDialog *HardGame)
    {
        if (HardGame->objectName().isEmpty())
            HardGame->setObjectName("HardGame");
        HardGame->resize(919, 764);
        GameArea = new QWidget(HardGame);
        GameArea->setObjectName("GameArea");
        GameArea->setGeometry(QRect(20, 60, 631, 591));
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

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        review7 = new QPushButton(GameArea);
        review7->setObjectName("review7");
        review7->setMinimumSize(QSize(0, 51));
        review7->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout->addWidget(review7);

        subject7 = new QProgressBar(GameArea);
        subject7->setObjectName("subject7");
        subject7->setMinimumSize(QSize(0, 31));
        subject7->setValue(24);

        horizontalLayout->addWidget(subject7);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        review8 = new QPushButton(GameArea);
        review8->setObjectName("review8");
        review8->setMinimumSize(QSize(0, 51));
        review8->setStyleSheet(QString::fromUtf8("font: 28pt \"MingLiU_MSCS-ExtB\";"));

        horizontalLayout_8->addWidget(review8);

        subject8 = new QProgressBar(GameArea);
        subject8->setObjectName("subject8");
        subject8->setMinimumSize(QSize(0, 31));
        subject8->setValue(24);

        horizontalLayout_8->addWidget(subject8);


        verticalLayout->addLayout(horizontalLayout_8);

        luck_and_mood = new QWidget(HardGame);
        luck_and_mood->setObjectName("luck_and_mood");
        luck_and_mood->setGeometry(QRect(20, 660, 888, 101));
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
        label = new QLabel(HardGame);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 10, 81, 51));
        label->setStyleSheet(QString::fromUtf8("font: 16pt \"MingLiU_MSCS-ExtB\";"));
        TimeLine = new QProgressBar(HardGame);
        TimeLine->setObjectName("TimeLine");
        TimeLine->setGeometry(QRect(92, 10, 651, 51));
        TimeLine->setMinimumSize(QSize(51, 51));
        TimeLine->setStyleSheet(QString::fromUtf8("color: rgb(0, 85, 255);"));
        TimeLine->setValue(100);
        TimeLine->setTextVisible(false);
        Time = new QLabel(HardGame);
        Time->setObjectName("Time");
        Time->setGeometry(QRect(750, 10, 71, 51));
        widget_3 = new QWidget(HardGame);
        widget_3->setObjectName("widget_3");
        widget_3->setGeometry(QRect(650, 60, 281, 591));
        widget_3->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 0);"));

        retranslateUi(HardGame);

        QMetaObject::connectSlotsByName(HardGame);
    } // setupUi

    void retranslateUi(QDialog *HardGame)
    {
        HardGame->setWindowTitle(QCoreApplication::translate("HardGame", "Dialog", nullptr));
        review1_6->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review2->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review3->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review4->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review5->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review6->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review7->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        review8->setText(QCoreApplication::translate("HardGame", "\345\244\215\344\271\240", nullptr));
        luck->setText(QCoreApplication::translate("HardGame", "\345\271\270\350\277\220\345\200\274", nullptr));
        mood->setText(QCoreApplication::translate("HardGame", "\345\277\203\346\203\205\345\200\274", nullptr));
        label->setText(QCoreApplication::translate("HardGame", "\346\227\266\351\227\264\347\272\277", nullptr));
        Time->setText(QCoreApplication::translate("HardGame", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HardGame: public Ui_HardGame {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HARDGAME_H
