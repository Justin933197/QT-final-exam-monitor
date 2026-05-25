#include "hardgame.h"
#include "ui_hardgame.h"

HardGame::HardGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HardGame)
{
    ui->setupUi(this);
}

HardGame::~HardGame()
{
    delete ui;
}
