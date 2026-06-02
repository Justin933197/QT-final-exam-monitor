#ifndef EASYGAME_H
#define EASYGAME_H

#include <QDialog>
#include<QTimer>
#include "event.h"


namespace Ui {
class EasyGame;
}

class EasyGame : public QDialog
{
    Q_OBJECT

public:
    explicit EasyGame(QWidget *parent = nullptr);
    ~EasyGame();

private slots:
    void updateTimeline();

    void updateEvent();

    void on_review1_clicked();

    void on_review2_clicked();

    void on_review3_clicked();

    void on_review4_clicked();
public slots:
    void onGreenClicked();
    void onRedClicked();

private:
    int index;
    int gradeloss=0;
    Ui::EasyGame *ui;
    QTimer *m_timer;
    QTimer *event_timer;
    double m_remainingTime;
    const double m_totalTime=30.0;


    double my_delay1=0.0;
    double my_delay2=0.0;
    double my_delay3=0.0;
    double my_delay4=0.0;

    QString contents[3] = {"e1:GTA6发售了，我必须立刻玩上GTA6！\n玩消耗未知时间且心情+20，不玩心情-30","e2:政治课论文DDL！\n写消耗未知时间，不写政治成绩-20"
    ,"e3:现在有志愿服务，是一个攒人品的好机会\n参加会增加运气值并损耗时间"};
    int Ymoodchange[3] = {20,0,0};
    int Yluckchange[3] = {0,0,20};
    int Ygradechange[3] = {0,0,0};
    int Ytimechange[3] = {-5,-5,-5};

    int Nmoodchange[3] = {-30,0,0};
    int Nluckchange[3] = {0,0,20};
    int Ngradechange[3] = {0,-20,0};
    int Ntimechange[3] = {0,0,0};



    int lowest[5]={0,50,50,40,30};
};

#endif // EASYGAME_H
