#include "choosewindow.h"
#include "ui_choosewindow.h" // 编译时会自动生成这个头文件
#include "easygame.h"
#include "ui_easygame.h"
#include "mediumgame.h"
#include "hardgame.h"

ChooseWindow::ChooseWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ChooseWindow)
{
    ui->setupUi(this); // 初始化界面
    this->setWindowTitle("选择游戏模式");
}

ChooseWindow::~ChooseWindow()
{
    delete ui;
}
void ChooseWindow::on_EasyButton_clicked()
{
    EasyGame *easygame=new EasyGame();
    easygame->setAttribute(Qt::WA_DeleteOnClose);
    easygame->show();
    this->hide();
}


void ChooseWindow::on_MiddleButton_clicked()
{
    MediumGame *mediumgame=new MediumGame();
    mediumgame->setAttribute(Qt::WA_DeleteOnClose);
    mediumgame->show();
    this->hide();
}


void ChooseWindow::on_HardButton_clicked()
{
    HardGame *hardgame=new HardGame();
    hardgame->setAttribute(Qt::WA_DeleteOnClose);
    hardgame->show();
    this->hide();
}

