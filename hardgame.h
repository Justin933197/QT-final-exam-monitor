#ifndef HARDGAME_H
#define HARDGAME_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class HardGame;
}
class PresetGameFeatures;

class HardGame : public QDialog
{
    Q_OBJECT

public:
    explicit HardGame(QWidget *parent = nullptr);
    ~HardGame();

private slots:
    void updateTimeline();
    void on_review1_clicked();
    void on_review2_clicked();
    void on_review3_clicked();
    void on_review4_clicked();
    void on_review5_clicked();
    void on_review6_clicked();
    void on_review7_clicked();
    void on_review8_clicked();

private:
    Ui::HardGame *ui;

    QTimer *m_timer;
    PresetGameFeatures *m_features = nullptr;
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

    // 数组大小扩大到 9，方便使用下标 1~8
    int lowest[9] = {0, 60, 60, 55, 55, 50, 50, 40, 40};
};

#endif // HARDGAME_H
