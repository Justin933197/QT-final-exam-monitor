#include "mediumgame.h"
#include "ui_mediumgame.h"
#include <QDebug>
#include <QMessageBox>

MediumGame::MediumGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MediumGame)
{
    ui->setupUi(this);
    this->setWindowTitle("中等模式");
    ui->TimeLine->setRange(0, 100);
    ui->TimeLine->setValue(100);

    // 假设 m_totalTime 在头文件已定义 (例如 60.0秒)
    m_remainingTime = m_totalTime;
    m_timer = new QTimer();

    // 连接定时器的信号到我们自定义的槽函数
    connect(m_timer, &QTimer::timeout, this, &MediumGame::updateTimeline);

    // 启动定时器，每 100 毫秒（0.1秒）触发一次 timeout 信号
    m_timer->start(100);

    // 【中等难度】初始分数降低
    int initial_value = 40;
    ui->subject1_6->setValue(initial_value);
    ui->subject2->setValue(initial_value);
    ui->subject3->setValue(initial_value);
    ui->subject4->setValue(initial_value);
    ui->subject5->setValue(initial_value);
    ui->subject6->setValue(initial_value);
}

MediumGame::~MediumGame()
{
    delete ui;
}

void MediumGame::updateTimeline()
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
    int p5=ui->subject5->value();
    int p6=ui->subject6->value();

    int mood = ui->mood_value->value();

    // 【中等难度】掉分速度加快
    if (my_delay1 > 0) {
        my_delay1 -= 0.1;
    } else {
        if (p1 <= lowest[1]) p1 = lowest[1];
        else p1 -= 2;
    }

    if (my_delay2 > 0) {
        my_delay2 -= 0.1;
    } else {
        if (p2 <= lowest[2]) p2 = lowest[2];
        else p2 -= 0.3;
    }

    if (my_delay3 > 0) {
        my_delay3 -= 0.1;
    } else {
        if (p3 <= lowest[3]) p3 = lowest[3];
        else p3 -= 2;
    }

    if (my_delay4 > 0) {
        my_delay4 -= 0.1;
    } else {
        if (p4 <= lowest[4]) p4 = lowest[4];
        else p4 -= 2;
    }
    if (my_delay5 > 0) my_delay5 -= 0.1;
    else p5 = (p5 <= lowest[5]) ? lowest[5] : p5 - 1; // 掉分较慢

    if (my_delay6 > 0) my_delay6 -= 0.1;
    else p6 = (p6 <= lowest[6]) ? lowest[6] : p6 - 2;

    // 心情自然恢复
    mood += 1;

    // 防止出现负数
    if(p1 < 0) p1 = 0;
    if(p2 < 0) p2 = 0;
    if(p3 < 0) p3 = 0;
    if(p4 < 0) p4 = 0;
    if(p5 < 0) p3 = 0;
    if(p6 < 0) p4 = 0;

    ui->subject1_6->setValue(p1);
    ui->subject2->setValue(static_cast<int>(p2));
    ui->subject3->setValue(p3);
    ui->subject4->setValue(p4);
    ui->subject5->setValue(p5);
    ui->subject6->setValue(p6);

    ui->mood_value->setValue(mood);

    int progress_value = static_cast<int>((m_remainingTime / m_totalTime) * 100);
    ui->TimeLine->setValue(progress_value);
    QString time = QString::number(m_remainingTime, 'f', 1) + "s";
    ui->Time->setText(time);
}

// ---------------- 点击复习逻辑 ----------------

void MediumGame::on_review1_clicked()
{
    int current_progress = ui->subject1_6->value();
    int current_mood = ui->mood_value->value();

    // 【中等难度】心情消耗增加，加成减弱
    current_mood -= 2;
    current_progress += 3 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay1 = 3.0; // 【中等难度】满分保护期缩短为 3.0 秒
    }
    if(current_progress <= 50){
        current_progress = 50;
    }
    ui->subject1_6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review2_clicked()
{
    int current_progress = ui->subject2->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 4;
    current_progress += 2 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay2 = 3.0;
    }
    if(current_progress <= 50){
        current_progress = 50;
    }
    ui->subject2->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review3_clicked()
{
    double current_progress = double(ui->subject3->value());
    int current_mood = ui->mood_value->value();

    current_mood -= 5;
    current_progress += 1 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay3 = 3.0;
    }
    if(current_progress <= 40){
        current_progress = 40;
    }
    ui->subject3->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review4_clicked()
{
    int current_progress = ui->subject4->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 6;
    current_progress += 2 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay4 = 3.0;
    }
    if(current_progress <= 30){
        current_progress = 30;
    }
    ui->subject4->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
void MediumGame::on_review5_clicked()
{
    int current_progress = ui->subject5->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 3;
    current_progress += 3 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay5 = 3.0;
    }
    if(current_progress <= 40) current_progress = 40;

    ui->subject5->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review6_clicked()
{
    int current_progress = ui->subject6->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 5;
    current_progress += 2 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay6 = 3.0;
    }
    if(current_progress <= 40) current_progress = 40;

    ui->subject6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}