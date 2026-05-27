#ifndef MEDIUMGAME_H
#define MEDIUMGAME_H

#include <QDialog>
#include <QTimer>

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
    void on_review1_clicked();
    void on_review2_clicked();
    void on_review3_clicked();
    void on_review4_clicked();
    void on_review5_clicked(); // 新增科目5
    void on_review6_clicked(); // 新增科目6

private:
    Ui::MediumGame *ui;

    QTimer *m_timer;
    double m_totalTime = 60.0;
    double m_remainingTime;

    double my_delay1 = 0.0;
    double my_delay2 = 0.0;
    double my_delay3 = 0.0;
    double my_delay4 = 0.0;
    double my_delay5 = 0.0; // 新增
    double my_delay6 = 0.0; // 新增

    // 数组大小扩大到 7，方便使用下标 1~6
    int lowest[7] = {0, 0, 0, 0, 0, 0, 0};
};

#endif // MEDIUMGAME_H