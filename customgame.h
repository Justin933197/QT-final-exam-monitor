#ifndef CUSTOMGAME_H
#define CUSTOMGAME_H

#include "customtypes.h"

#include <QDialog>
#include <QVector>

class QLabel;
class QProgressBar;
class QPushButton;
class QTimer;
class TimelineWidget;

class CustomGame : public QDialog
{
    Q_OBJECT

public:
    explicit CustomGame(const QVector<SubjectConfig> &configs, QWidget *parent = nullptr);
    ~CustomGame() override;

private slots:
    void updateGame();
    void reviewSubject(int index);
    void collectItem();

private:
    struct SubjectState {
        SubjectConfig config;
        double mastery = 0.0;
        double protectionSeconds = 0.0;
        int examScore = -1;
        QProgressBar *progress = nullptr;
        QPushButton *reviewButton = nullptr;
        QLabel *resultLabel = nullptr;
    };

    void buildInterface();
    void refreshInterface();
    void updateReviewButtons();
    void processExams();
    void finishGame();
    void spawnItem();
    void hideItem();
    void showRandomEvent();
    int randomActiveSubject() const;

    QVector<SubjectState> m_subjects;
    QTimer *m_timer = nullptr;
    TimelineWidget *m_timeline = nullptr;
    QProgressBar *m_moodBar = nullptr;
    QProgressBar *m_luckBar = nullptr;
    QLabel *m_timeLabel = nullptr;
    QLabel *m_statusLabel = nullptr;
    QPushButton *m_itemButton = nullptr;
    QLabel *m_itemHint = nullptr;

    double m_elapsedSeconds = 0.0;
    double m_totalSeconds = 1.0;
    double m_mood = 100.0;
    double m_luck = 30.0;
    double m_exhaustedSeconds = 0.0;
    double m_nextItemSeconds = 4.0;
    double m_itemVisibleSeconds = 0.0;
    double m_nextEventSeconds = 9.0;
    int m_itemSubject = -1;
    bool m_eventOpen = false;
    bool m_finished = false;
};

#endif // CUSTOMGAME_H
