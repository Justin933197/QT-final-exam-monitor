#include "hardgame.h"
#include "ui_hardgame.h"
#include <QDebug>
#include <QMessageBox>

HardGame::HardGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HardGame)
{
    ui->setupUi(this);
    this->setWindowTitle("困难模式");
    ui->TimeLine->setRange(0, 100);
    ui->TimeLine->setValue(100);

    // 假设 m_totalTime 已在头文件中定义 (例如 60.0秒)
    m_remainingTime = m_totalTime;
    m_timer = new QTimer();

    // 连接定时器的信号到我们自定义的槽函数
    connect(m_timer, &QTimer::timeout, this, &HardGame::updateTimeline);

    // 启动定时器，每 100 毫秒（0.1秒）触发一次 timeout 信号
    m_timer->start(100);

    // 【难度提升】初始分数极低，开局即高压 (从 50 降到 20)
    int initial_value = 20;
    ui->subject1_6->setValue(initial_value);
    ui->subject2->setValue(initial_value);
    ui->subject3->setValue(initial_value);
    ui->subject4->setValue(initial_value);
    ui->subject5->setValue(initial_value);
    ui->subject6->setValue(initial_value);
    ui->subject7->setValue(initial_value);
    ui->subject8->setValue(initial_value);

}

HardGame::~HardGame()
{
    delete ui;
}

void HardGame::updateTimeline()
{
    m_remainingTime -= 0.1;
    if(m_remainingTime <= 0){
        m_remainingTime = 0;
        m_timer->stop(); // 时间到了，停止定时器
        // 关闭整个界面，变灰无法使用
        this->setEnabled(false);
        QMessageBox::information(this, "注意", "复习时间到了！");
        this->close();
        return;
    }

    int p1 = ui->subject1_6->value();
    double p2 = ui->subject2->value();
    int p3 = ui->subject3->value();
    int p4 = ui->subject4->value();
    int p5 = ui->subject5->value();
    int p6 = ui->subject6->value();
    int p7 = ui->subject7->value();
    int p8 = ui->subject8->value();
    int mood = ui->mood_value->value();

    // 【难度提升】自然掉分速度大幅加快
    if (my_delay1 > 0) {
        my_delay1 -= 0.1;
    } else {
        if (p1 <= lowest[1]) p1 = lowest[1];
        else p1 -= 3; // 原为 -1
    }

    if (my_delay2 > 0) {
        my_delay2 -= 0.1;
    } else {
        if (p2 <= lowest[2]) p2 = lowest[2];
        else p2 -= 1.0; // 原为 -0.1
    }

    if (my_delay3 > 0) {
        my_delay3 -= 0.1;
    } else {
        if (p3 <= lowest[3]) p3 = lowest[3];
        else p3 -= 3; // 原为 -1
    }

    if (my_delay4 > 0) {
        my_delay4 -= 0.1;
    } else {
        if (p4 <= lowest[4]) p4 = lowest[4];
        else p4 -= 3; // 原为 -1
    }
    if (my_delay5 > 0) my_delay5 -= 0.1;
    else p5 = (p5 <= lowest[5]) ? lowest[5] : p5 - 1; // 掉分较慢



    if (my_delay6 > 0) my_delay6 -= 0.1;
    else p6 = (p6 <= lowest[6]) ? lowest[6] : p6 - 3;

    if (my_delay7 > 0) my_delay7 -= 0.1;
    else p7 = (p7 <= lowest[7]) ? lowest[7] : p7 - 4; // 掉分极快

    if (my_delay8 > 0) my_delay8 -= 0.1;
    else p8 = (p8 <= lowest[8]) ? lowest[8] : p8 - 2;
    // 心情恢复速度与 Easy 保持一致
    mood += 1;

    // 防止出现负数
    if(p1 < 0) p1 = 0;
    if(p2 < 0) p2 = 0;
    if(p3 < 0) p3 = 0;
    if(p4 < 0) p4 = 0;
    if(p5 < 0) p5 = 0;
    if(p6 < 0) p6 = 0;
    if(p7 < 0) p7 = 0;
    if(p8 < 0) p8 = 0;

    ui->subject1_6->setValue(p1);
    ui->subject2->setValue(static_cast<int>(p2));
    ui->subject3->setValue(p3);
    ui->subject4->setValue(p4);
    ui->subject5->setValue(p5);
    ui->subject6->setValue(p6);
    ui->subject7->setValue(p7);
    ui->subject8->setValue(p8);

    ui->mood_value->setValue(mood);

    int progress_value = static_cast<int>((m_remainingTime / m_totalTime) * 100);
    ui->TimeLine->setValue(progress_value);
    QString time = QString::number(m_remainingTime, 'f', 1) + "s";
    ui->Time->setText(time);
}

// ---------------- 点击复习逻辑 ----------------

void HardGame::on_review1_clicked()
{
    int current_progress = ui->subject1_6->value();
    int current_mood = ui->mood_value->value();

    // 【难度提升】心情消耗极大，且心情加成系数严重削弱
    current_mood -= 4; // 原为 -1
    current_progress += 2 + current_mood / 20; // 基础加成降为 2，加成系数由 /10 降为 /20

    if(current_progress >= 100){
        current_progress = 100;
        my_delay1 = 1.5; // 【难度提升】满分保护期极短 (从 5.0 秒降为 1.5 秒)
    }
    if(current_progress <= 50){
        current_progress = 50;
    }
    ui->subject1_6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review2_clicked()
{
    int current_progress = ui->subject2->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 6; // 原为 -2
    current_progress += 1 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay2 = 1.5;
    }
    if(current_progress <= 50){
        current_progress = 50;
    }
    ui->subject2->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review3_clicked()
{
    double current_progress = double(ui->subject3->value());
    int current_mood = ui->mood_value->value();

    current_mood -= 8; // 原为 -3
    current_progress += 1 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay3 = 1.5;
    }
    if(current_progress <= 40){
        current_progress = 40;
    }
    ui->subject3->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review4_clicked()
{
    int current_progress = ui->subject4->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 10; // 原为 -4
    current_progress += 1 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay4 = 1.5;
    }
    if(current_progress <= 30){
        current_progress = 30;
    }
    ui->subject4->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
void HardGame::on_review5_clicked()
{
    int current_progress = ui->subject5->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 5;
    current_progress += 2 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay5 = 1.5;
    }
    if(current_progress <= 40) current_progress = 40;
    ui->subject5->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review6_clicked()
{
    int current_progress = ui->subject6->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 7;
    current_progress += 1 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay6 = 1.5;
    }
    if(current_progress <= 30) current_progress = 30;
    ui->subject6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review7_clicked()
{
    int current_progress = ui->subject7->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 9; // 极高心情消耗
    current_progress += 1 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay7 = 1.5;
    }
    if(current_progress <= 30) current_progress = 30;
    ui->subject7->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review8_clicked()
{
    int current_progress = ui->subject8->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 6;
    current_progress += 2 + current_mood / 20;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay8 = 1.5;
    }
    if(current_progress <= 20) current_progress = 20;
    ui->subject8->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}