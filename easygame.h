#ifndef EASYGAME_H
#define EASYGAME_H

#include <QDialog>
#include<QTimer>

namespace Ui {
class EasyGame;
}
class PresetGameFeatures;

class EasyGame : public QDialog
{
    Q_OBJECT

public:
    explicit EasyGame(QWidget *parent = nullptr);
    ~EasyGame();

private slots:
    void updateTimeline();

    void on_review1_clicked();

    void on_review2_clicked();

    void on_review3_clicked();

    void on_review4_clicked();

private:
    Ui::EasyGame *ui;
    QTimer *m_timer;
    PresetGameFeatures *m_features = nullptr;
    double m_remainingTime;
    const double m_totalTime=30.0;

    double my_delay1=0.0;
    double my_delay2=0.0;
    double my_delay3=0.0;
    double my_delay4=0.0;

    int lowest[5]={0,50,50,40,30};
};

#endif // EASYGAME_H
