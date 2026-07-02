#include "hardgame.h"
#include "ui_hardgame.h"
#include "gamestyle.h"
#include "presetgamefeatures.h"
#include <QDebug>
#include <QMessageBox>

HardGame::HardGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HardGame)
{
    ui->setupUi(this);
    this->setWindowTitle("困难模式");
    applyPresetGameLayout(this, tr("困难模式"), 8,
                          tr("科目最多、初始掌握度低且遗忘较快，需要持续取舍并管理心情。"));
    ui->TimeLine->setRange(0, 100);
    ui->TimeLine->setValue(100);


    m_remainingTime = m_totalTime;
    m_timer = new QTimer();

    connect(m_timer, &QTimer::timeout, this, &HardGame::updateTimeline);

    m_timer->start(100);
    m_features = new PresetGameFeatures(this, 8);
}
HardGame::~HardGame()
{
    delete ui;
}

void HardGame::updateTimeline()
{
    if (property("presetEventOpen").toBool())
        return;
    m_remainingTime -= 0.1;
    if(m_remainingTime <= 0){
        m_remainingTime = 0;
        m_timer->stop(); // 时间到了，停止定时器
        ui->TimeLine->setValue(0);
        ui->Time->setText("0.0s");
        m_features->stop();
        showGameFinishedDialog(this, tr("期末周结束"), m_features->scoreSummary());
        return;
    }

    int p1 = ui->subject1->value();
    int p2 = ui->subject2->value();
    int p3 = ui->subject3->value();
    int p4 = ui->subject4->value();
    int p5 = ui->subject5->value();
    int p6 = ui->subject6->value();
    int p7 = ui->subject7->value();
    int p8 = ui->subject8->value();
    int mood = ui->mood_value->value();

    if (my_delay1 > 0) {
        my_delay1 -= 0.1;
    } else {
        if (p1 <= lowest[1]) p1 = lowest[1];
        else p1 -= 1;
    }

    if (my_delay2 > 0) {
        my_delay2 -= 0.1;
    } else {
        if (p2 <= lowest[2]) p2 = lowest[2];
        else p2 -= 1;
    }

    if (my_delay3 > 0) {
        my_delay3 -= 0.1;
    } else {
        if (p3 <= lowest[3]) p3 = lowest[3];
        else p3 -= 1;
    }

    if (my_delay4 > 0) {
        my_delay4 -= 0.1;
    } else {
        if (p4 <= lowest[4]) p4 = lowest[4];
        else p4 -= 1;
    }
    if (my_delay5 > 0) my_delay5 -= 0.1;
    else p5 = (p5 <= lowest[5]) ? lowest[5] : p5 - 1; // 掉分较慢



    if (my_delay6 > 0) my_delay6 -= 0.1;
    else p6 = (p6 <= lowest[6]) ? lowest[6] : p6 - 2;

    if (my_delay7 > 0) my_delay7 -= 0.1;
    else p7 = (p7 <= lowest[7]) ? lowest[7] : p7 - 2; // 掉分极快

    if (my_delay8 > 0) my_delay8 -= 0.1;
    else p8 = (p8 <= lowest[8]) ? lowest[8] : p8 - 3;
    mood += 1;
    ui->subject1->setValue(p1);
    ui->subject2->setValue(p2);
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

void HardGame::on_review1_clicked()
{
    int current_progress = ui->subject1->value();
    int current_mood = ui->mood_value->value();
    current_mood -= 1;
    current_progress += 4 + current_mood / 10; // 基础加成降为 2，加成系数由 /10 降为 /20

    if(current_progress >= 100){
        current_progress = 100;
        my_delay1 = 5;
    }
    ui->subject1->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review2_clicked()
{
    int current_progress = ui->subject2->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay2 = 5;
    }
    ui->subject2->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
void HardGame::on_review3_clicked()
{
    double current_progress = double(ui->subject3->value());
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay3 = 5;
    }
    ui->subject3->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review4_clicked()
{
    int current_progress = ui->subject4->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay4 = 5;
    }
    ui->subject4->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
void HardGame::on_review5_clicked()
{
    int current_progress = ui->subject5->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 3 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay5 = 5;
    }
    ui->subject5->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review6_clicked()
{
    int current_progress = ui->subject6->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 3 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay6 = 5;
    }
    ui->subject6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review7_clicked()
{
    int current_progress = ui->subject7->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 3 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay7 = 4;
    }
    ui->subject7->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void HardGame::on_review8_clicked()
{
    int current_progress = ui->subject8->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 3;
    current_progress += 4 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay8 = 4;
    }
    ui->subject8->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
