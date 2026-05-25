#include "mediumgame.h"
#include "ui_mediumgame.h"

MediumGame::MediumGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MediumGame)
{
    ui->setupUi(this);
}

MediumGame::~MediumGame()
{
    delete ui;
}
