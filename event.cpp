#include "event.h"
#include "ui_event.h"
#include "easygame.h"
#include "mediumgame.h"
#include "hardgame.h"
Event::Event(EasyGame *easygame,MediumGame *mediumgame,HardGame *hardgame,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Event)
{
    ui->setupUi(this);
    setWindowFlag(Qt::WindowCloseButtonHint, false);
    connect(ui->green,
            &QPushButton::clicked,
            easygame,
            &EasyGame::onGreenClicked);
    connect(ui->red,
            &QPushButton::clicked,
            easygame,
            &EasyGame::onRedClicked);
    connect(ui->green,
            &QPushButton::clicked,
            mediumgame,
            &MediumGame::onGreenClicked);
    connect(ui->red,
            &QPushButton::clicked,
            mediumgame,
            &MediumGame::onRedClicked);
    connect(ui->green,
            &QPushButton::clicked,
            hardgame,
            &HardGame::onGreenClicked);
    connect(ui->red,
            &QPushButton::clicked,
            hardgame,
            &HardGame::onRedClicked);
}

Event::~Event()
{
    delete ui;
}

void Event::on_green_clicked()
{
    close();
}



void Event::on_red_clicked()
{
    close();
}

