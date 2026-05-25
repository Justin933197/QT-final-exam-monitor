#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "choosewindow.h" // 1. 必须引入新窗口的头文件

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 当主界面的按钮被点击时
void MainWindow::on_model1_clicked()
{
    // 实例化新窗口
    ChooseWindow *chooseWin = new ChooseWindow();
    // 关闭时自动释放内存
    chooseWin->setAttribute(Qt::WA_DeleteOnClose);
    // 显示新窗口
    chooseWin->show();
    this->hide();
}