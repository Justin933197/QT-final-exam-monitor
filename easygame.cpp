#include "easygame.h"
#include "ui_easygame.h"
#include "gamestyle.h"
#include "presetgamefeatures.h"
#include<QDebug>
#include <QMessageBox>


EasyGame::EasyGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EasyGame)
{
    ui->setupUi(this);
    this->setWindowTitle("简单模式");
    applyPresetGameLayout(this, tr("简单模式"), 4,
                          tr("科目较少、初始掌握度较高，适合熟悉复习与遗忘机制。"));
    ui->TimeLine->setRange(0,100);
    ui->TimeLine->setValue(100);
    m_remainingTime=m_totalTime;
    m_timer=new QTimer();

    //连接定时器的信号到我们自定义的槽函数
    connect(m_timer,&QTimer::timeout,this,&EasyGame::updateTimeline);

    //启动定时器，每 100 毫秒（0.1秒）触发一次 timeout 信号
    m_timer->start(100);

    int initial_value=50;
    ui->subject1->setValue(initial_value);
    ui->subject2->setValue(initial_value);
    ui->subject3->setValue(initial_value);
    ui->subject4->setValue(initial_value);
    m_features = new PresetGameFeatures(this, 4);
}

EasyGame::~EasyGame()
{
    delete ui;
}

void EasyGame::updateTimeline(){
    if (property("presetEventOpen").toBool())
        return;
    m_remainingTime-=0.1;
    if(m_remainingTime<=0){
        m_remainingTime=0;
        m_timer->stop();// 时间到了，停止定时器
        ui->TimeLine->setValue(0);
        ui->Time->setText("0.0s");
        m_features->stop();
        showGameFinishedDialog(this, tr("期末周结束"), m_features->scoreSummary());
        return;

    }
    int p1=ui->subject1->value();
    double p2=ui->subject2->value();
    int p3=ui->subject3->value();
    int p4=ui->subject4->value();
    int mood=ui->mood_value->value();
    if (my_delay1>0){
        my_delay1-=0.1;
    }
    else{
        if (p1<=lowest[1]){
            p1=lowest[1];
        }
        else{
            p1-=1;
        }
    }

    if (my_delay2>0){
        my_delay2-=0.1;
    }
    else{
        if (p2<=lowest[2]){
            p2=lowest[2];
        }
        else{
            p2-=1;
        }
    }

    if (my_delay3>0){
        my_delay3-=0.1;
    }
    else{
        if (p3<=lowest[3]){
            p3=lowest[3];
        }
        else{
            p3-=1;
        }
    }

    if (my_delay4>0){
        my_delay4-=0.1;
    }
    else{
        if (p4<=lowest[4]){
            p4=lowest[4];
        }
        else{
            p4-=1;
        }
    }

    mood+=1;

    if(p1 < 0) p1 = 0;
    if(p2 < 0) p2 = 0;
    if(p3 < 0) p3 = 0;
    if(p4 < 0) p4 = 0;

    ui->subject1->setValue(p1);
    ui->subject2->setValue(static_cast<int>(p2));
    ui->subject3->setValue(p3);
    ui->subject4->setValue(p4);
    ui->mood_value->setValue(mood);
    int progress_value=static_cast<int>((m_remainingTime/m_totalTime)*100);
    ui->TimeLine->setValue(progress_value);
    QString time = QString::number(m_remainingTime, 'f', 1) + "s";
    ui->Time->setText(time);
}

void EasyGame::on_review1_clicked()
{
    int current_progress=ui->subject1->value();
    int current_mood=ui->mood_value->value();
    current_mood-=1;

    current_progress+=4+current_mood/10;

    if(current_progress>=100){
        current_progress=100;
        my_delay1 = 5.0;
    }
    if(current_progress<=50){
        current_progress=50;
    }
    ui->subject1->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}


void EasyGame::on_review2_clicked()
{
    int current_progress=ui->subject2->value();
    int current_mood=ui->mood_value->value();
    current_mood-=2;


    current_progress+=3+current_mood/10;

    if(current_progress>=100){
        current_progress=100;
        my_delay2 = 5.0;
    }
    if(current_progress<=50){
        current_progress=50;
    }
    ui->subject2->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}


void EasyGame::on_review3_clicked()
{
    double current_progress=double(ui->subject3->value());
    int current_mood=ui->mood_value->value();
    current_mood-=3;

    current_progress+=2+current_mood/10;

    if(current_progress>=100){
        current_progress=100;
        my_delay3 = 5.0;
    }
    if(current_progress<=40){
        current_progress=40;
    }
    ui->subject3->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}



void EasyGame::on_review4_clicked()
{
    int current_progress=ui->subject4->value();
    int current_mood=ui->mood_value->value();
    current_mood-=4;

    current_progress+=3+current_mood/10;

    if(current_progress>=100){
        current_progress=100;
        my_delay4 = 5.0;
    }
    if(current_progress<=30){
        current_progress=30;
    }
    ui->subject4->setValue(current_progress);
    ui->mood_value->setValue(current_mood);
}

