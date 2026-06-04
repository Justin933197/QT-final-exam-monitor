#include "easygame.h"
#include "ui_easygame.h"
#include<QDebug>
#include <QMessageBox>
#include <QRandomGenerator>
#include "event.h"
#include "ui_event.h"


const int LUCKEFFECT = 10;
EasyGame::EasyGame(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EasyGame)
{
    ui->setupUi(this);
    this->setWindowTitle("简单模式");
    ui->TimeLine->setRange(0,100);
    ui->TimeLine->setValue(100);
    m_remainingTime=m_totalTime;
    m_timer=new QTimer();

    //连接定时器的信号到我们自定义的槽函数
    connect(m_timer,&QTimer::timeout,this,&EasyGame::updateTimeline);

    //启动定时器，每 100 毫秒（0.1秒）触发一次 timeout 信号
    m_timer->start(100);

    event_timer = new QTimer();
    connect(event_timer,&QTimer::timeout,this,&EasyGame::updateEvent);
    event_timer->start(10000); //event信号间隔时间10秒

    int initial_value=50;
    ui->subject1->setValue(initial_value);
    ui->subject2->setValue(initial_value);
    ui->subject3->setValue(initial_value);
    ui->subject4->setValue(initial_value);
}

EasyGame::~EasyGame()
{
    delete ui;
}

void EasyGame::updateEvent(){
    index = QRandomGenerator::global()->bounded(0, 3);
    //ui->eventContent->setText(contents[index]);
    Event *ev=new Event(this,nullptr,nullptr);
    ev->setModal(true);
    ev->setAttribute(Qt::WA_DeleteOnClose);
    ev->show();
    ev->ui->event_content->setText(contents[index]);
}

void EasyGame::updateTimeline(){
    int p1=ui->subject1->value();
    int p2=ui->subject2->value();
    int p3=ui->subject3->value();
    int p4=ui->subject4->value();
    int mood=ui->mood_value->value();
    int luck = ui->lucky_value->value();
    m_remainingTime-=0.1;
    if(m_remainingTime<=0){
        m_remainingTime=0;
        m_timer->stop();// 时间到了，停止定时器
        //关闭整个界面，变灰无法使用
        event_timer->stop();
        double luckchange = (luck-50)/50 * LUCKEFFECT;
        double dd = (p1+p2+p3+p4)/4+gradeloss/4 + luckchange;
        this->setEnabled(false);
        QMessageBox::information(this, "注意",QString("复习时间到了！\n您的得分是%1").arg(dd,0,'f',2));
        this->close();
        return;

    }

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
            p2-=0.1;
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

void EasyGame::onGreenClicked(){
    int cur_mood = ui->mood_value->value();
    int cur_luck = ui->lucky_value->value();


    cur_mood += Ymoodchange[index];
    cur_luck += Yluckchange[index];
    m_remainingTime+=Ytimechange[index];
    gradeloss+=Ygradechange[index];

    ui->mood_value->setValue(cur_mood);
    ui->lucky_value->setValue(cur_luck);
}

void EasyGame::onRedClicked(){
    int cur_mood = ui->mood_value->value();
    int cur_luck = ui->lucky_value->value();


    cur_mood += Nmoodchange[index];
    cur_luck += Nluckchange[index];
    m_remainingTime+=Ntimechange[index];
    gradeloss+=Ngradechange[index];

    ui->mood_value->setValue(cur_mood);
    ui->lucky_value->setValue(cur_luck);
}
