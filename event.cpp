#include "event.h"
#include "ui_event.h"
#include "easygame.h"

Event::Event(EasyGame *easygame,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Event)
{
    ui->setupUi(this);
    connect(ui->green,
            &QPushButton::clicked,
            easygame,
            &EasyGame::onGreenClicked);
    connect(ui->red,
            &QPushButton::clicked,
            easygame,
            &EasyGame::onRedClicked);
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

