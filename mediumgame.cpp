#include "mediumgame.h"
#include "ui_mediumgame.h"
#include "gamestyle.h"
#include "presetgamefeatures.h"
#include <QDebug>
#include <QMessageBox>

MediumGame::MediumGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MediumGame)
{
    ui->setupUi(this);
    this->setWindowTitle("中等模式");
    applyPresetGameLayout(this, tr("中等模式"), 6,
                          tr("科目数量和遗忘速度有所提升，需要更合理地分配复习节奏。"));
    ui->TimeLine->setRange(0, 100);
    ui->TimeLine->setValue(100);


    m_remainingTime = m_totalTime;
    m_timer = new QTimer();

    connect(m_timer, &QTimer::timeout, this, &MediumGame::updateTimeline);

    // 启动定时器，每 100 毫秒（0.1秒）触发一次 timeout 信号
    m_timer->start(100);
    m_features = new PresetGameFeatures(this, 6);

}

MediumGame::~MediumGame()
{
    delete ui;
}

void MediumGame::updateTimeline()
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
    int p5=ui->subject5->value();
    int p6=ui->subject6->value();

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
        else p4 -= 2;
    }
    if (my_delay5 > 0) my_delay5 -= 0.1;
    else p5 = (p5 <= lowest[5]) ? lowest[5] : p5 - 2;

    if (my_delay6 > 0) my_delay6 -= 0.1;
    else p6 = (p6 <= lowest[6]) ? lowest[6] : p6 - 1;

    mood += 1;


    ui->subject1->setValue(p1);
    ui->subject2->setValue(p2);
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
void MediumGame::on_review1_clicked()
{
    int current_progress = ui->subject1->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay1 = 5.0;
    }
    ui->subject1->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review2_clicked()
{
    int current_progress = ui->subject2->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay2 = 5.0;
    }
    ui->subject2->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review3_clicked()
{
    int current_progress = double(ui->subject3->value());
    int current_mood = ui->mood_value->value();

    current_mood -= 1;
    current_progress += 4 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay3 = 5.0;
    }
    ui->subject3->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review4_clicked()
{
    int current_progress = ui->subject4->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 4 + current_mood / 15;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay4 = 4.5;
    }
    ui->subject4->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
void MediumGame::on_review5_clicked()
{
    int current_progress = ui->subject5->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 3 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay5 = 4.5;
    }
    ui->subject5->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

void MediumGame::on_review6_clicked()
{
    int current_progress = ui->subject6->value();
    int current_mood = ui->mood_value->value();

    current_mood -= 2;
    current_progress += 3 + current_mood / 10;

    if(current_progress >= 100){
        current_progress = 100;
        my_delay6 = 4.0;
    }

    ui->subject6->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}
