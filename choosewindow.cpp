#include "choosewindow.h"
#include "ui_choosewindow.h" // 编译时会自动生成这个头文件
#include "easygame.h"
#include "ui_easygame.h"
#include "mediumgame.h"
#include "hardgame.h"
#include "gamestyle.h"

ChooseWindow::ChooseWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ChooseWindow)
{
    ui->setupUi(this); // 初始化界面
    this->setWindowTitle("选择游戏模式");
    applySelectionWindowStyle(
        this, tr("选择预设难度"),
        tr("难度越高，科目越多、遗忘越快，复习安排也更紧张。"),
        {ui->EasyButton, ui->MiddleButton, ui->HardButton});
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

