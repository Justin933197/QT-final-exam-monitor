#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "choosewindow.h" // 1. 必须引入新窗口的头文件
#include "customgame.h"
#include "customsetupdialog.h"
#include "gamestyle.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(tr("期末周模拟"));
    applySelectionWindowStyle(
        this, tr("期末周模拟"),
        tr("在有限时间内安排复习，管理掌握度、心情与运气。"),
        {ui->model1, ui->model2});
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

void MainWindow::on_model2_clicked()
{
    CustomSetupDialog setup(this);
    if (setup.exec() != QDialog::Accepted)
        return;

    auto *game = new CustomGame(setup.subjectConfigs());
    game->setAttribute(Qt::WA_DeleteOnClose);
    connect(game, &QDialog::finished, this, [this] { show(); });
    game->show();
    hide();
}
