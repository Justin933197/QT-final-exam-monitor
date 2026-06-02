/********************************************************************************
** Form generated from reading UI file 'event.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EVENT_H
#define UI_EVENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Event
{
public:
    QLabel *event_content;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *green;
    QPushButton *red;

    void setupUi(QDialog *Event)
    {
        if (Event->objectName().isEmpty())
            Event->setObjectName("Event");
        Event->resize(400, 300);
        event_content = new QLabel(Event);
        event_content->setObjectName("event_content");
        event_content->setGeometry(QRect(50, 40, 301, 181));
        layoutWidget = new QWidget(Event);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(30, 250, 341, 26));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        green = new QPushButton(layoutWidget);
        green->setObjectName("green");
        green->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 120);"));

        horizontalLayout->addWidget(green);

        red = new QPushButton(layoutWidget);
        red->setObjectName("red");
        red->setStyleSheet(QString::fromUtf8("background-color: rgb(168, 0, 3);"));

        horizontalLayout->addWidget(red);


        retranslateUi(Event);

        QMetaObject::connectSlotsByName(Event);
    } // setupUi

    void retranslateUi(QDialog *Event)
    {
        Event->setWindowTitle(QCoreApplication::translate("Event", "Dialog", nullptr));
        event_content->setText(QCoreApplication::translate("Event", "TextLabel", nullptr));
        green->setText(QCoreApplication::translate("Event", "YES", nullptr));
        red->setText(QCoreApplication::translate("Event", "NO", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Event: public Ui_Event {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EVENT_H
