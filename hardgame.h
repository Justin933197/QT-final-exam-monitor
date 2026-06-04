#ifndef HARDGAME_H
#define HARDGAME_H

#include <QDialog>
#include <QTimer>
#include "event.h"

namespace Ui {
class HardGame;
}

class HardGame : public QDialog
{
    Q_OBJECT

public:
    explicit HardGame(QWidget *parent = nullptr);
    ~HardGame();

private slots:
    void updateTimeline();
    void updateEvent();
    void on_review1_clicked();
    void on_review2_clicked();
    void on_review3_clicked();
    void on_review4_clicked();
    void on_review5_clicked(); // 5
    void on_review6_clicked(); // 6
    void on_review7_clicked(); // 7
    void on_review8_clicked(); // 8
public slots:
    void onGreenClicked();
    void onRedClicked();
private:
    Ui::HardGame *ui;
    int index;
    int gradeloss=0;
    QTimer *m_timer;
    QTimer *event_timer;
    double m_totalTime = 60.0;
    double m_remainingTime;

    double my_delay1 = 0.0;
    double my_delay2 = 0.0;
    double my_delay3 = 0.0;
    double my_delay4 = 0.0;
    double my_delay5 = 0.0;
    double my_delay6 = 0.0;
    double my_delay7 = 0.0;
    double my_delay8 = 0.0;

    QString contents[7] = {"e1:GTA6发售了，我必须立刻玩上GTA6！\n玩消耗未知时间且心情+20，不玩心情-30","e2:政治课论文DDL！\n写消耗未知时间，不写政治成绩-20"
                           ,"e3:现在有志愿服务，是一个攒人品的好机会\n参加会增加运气值并损耗时间","e4:你对象叫你去约会\n去消耗未知时间且心情+30，不去心情-50"
                           ,"e5:你最喜欢的明星来到了你的城市开演唱会，但抢票需要运气\n去看会损耗时间、损耗运气、心情加满，不去心情-40"
                        ,"e6:中国队史无前例地站上了世界杯决赛的赛场，是否观赛？\n看会将大量运气输送给中国队，不看会损耗大量心情"
                        ,"e7:你所在的社团有紧急任务要交给你，可能干扰你的复习节奏，你是否接受？"};
    int Ymoodchange[7] = {20,0,0,30,100,0,-10};
    int Yluckchange[7] = {0,0,20,0,-15,-30,40};
    int Ygradechange[7] = {0,0,0,0,0,0,0};
    int Ytimechange[7] = {-5,-5,-5,-10,-15,0,-10};

    int Nmoodchange[7] = {-30,0,0,-50,-40,-30,0};
    int Nluckchange[7] = {0,0,0,0,0,0,0};
    int Ngradechange[7] = {0,-20,0,0,0,0,0};
    int Ntimechange[7] = {0,0,0,0,0,0,0};


    // 数组大小扩大到 9，方便使用下标 1~8
    int lowest[9] = {20, 20, 20, 20, 20, 20, 20, 20, 20};
};

#endif // HARDGAME_H
