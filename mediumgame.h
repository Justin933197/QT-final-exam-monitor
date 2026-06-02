#ifndef MEDIUMGAME_H
#define MEDIUMGAME_H

#include <QDialog>
#include <QTimer>
#include "event.h"

namespace Ui {
class MediumGame;
}

class MediumGame : public QDialog
{
    Q_OBJECT

public:
    explicit MediumGame(QWidget *parent = nullptr);
    ~MediumGame();

private slots:
    void updateTimeline();
    void updateEvent();
    void on_review1_clicked();
    void on_review2_clicked();
    void on_review3_clicked();
    void on_review4_clicked();
    void on_review5_clicked(); // 新增科目5
    void on_review6_clicked(); // 新增科目6
public slots:
    void onGreenClicked();
    void onRedClicked();
private:
    int index;
    int gradeloss=0;
    Ui::MediumGame *ui;

    QTimer *m_timer;
    QTimer *event_timer;
    double m_totalTime = 60.0;
    double m_remainingTime;

    double my_delay1 = 0.0;
    double my_delay2 = 0.0;
    double my_delay3 = 0.0;
    double my_delay4 = 0.0;
    double my_delay5 = 0.0; // 新增
    double my_delay6 = 0.0; // 新增

    QString contents[5] = {"e1:GTA6发售了，我必须立刻玩上GTA6！\n玩消耗未知时间且心情+20，不玩心情-30","e2:政治课论文DDL！\n写消耗未知时间，不写政治成绩-20"
                           ,"e3:现在有志愿服务，是一个攒人品的好机会\n参加会增加运气值并损耗时间","e4:你对象叫你去约会\n去消耗未知时间且心情+30，不去心情-50"
                            ,"e5:你最喜欢的明星来到了你的城市开演唱会，但抢票需要运气\n去看会损耗时间、损耗运气、心情加满，不去心情-40"};
    int Ymoodchange[5] = {20,0,0,30,100};
    int Yluckchange[5] = {0,0,20,0,-15};
    int Ygradechange[5] = {0,0,0,0,0};
    int Ytimechange[5] = {-5,-5,-5,-10,-15};

    int Nmoodchange[5] = {-30,0,0,-50,-40};
    int Nluckchange[5] = {0,0,20,0,0};
    int Ngradechange[5] = {0,-20,0,0,0};
    int Ntimechange[5] = {0,0,0,0,0};


    // 数组大小扩大到 7，方便使用下标 1~6
    int lowest[7] = {40, 40, 40, 40, 40, 40, 40};
};

#endif // MEDIUMGAME_H