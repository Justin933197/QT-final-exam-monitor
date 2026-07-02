#ifndef PRESETGAMEFEATURES_H
#define PRESETGAMEFEATURES_H

#include <QObject>
#include <QVector>

class QDialog;
class QLabel;
class QProgressBar;
class QPushButton;
class QTimer;

class PresetGameFeatures : public QObject
{
public:
    PresetGameFeatures(QDialog *dialog, int subjectCount);

    void stop();
    QString scoreSummary() const;

private:
    void scheduleNextItem();
    void spawnItem();
    void collectItem();
    void hideItem();
    void scheduleNextEvent();
    void showEvent();
    void applyEffect(int allSubjects, int randomSubject, int mood, int luck);
    int takeRandomIndex(QVector<int> &remaining, int contentCount) const;
    int randomSubjectIndex() const;
    void setStatus(const QString &text);

    QDialog *m_dialog = nullptr;
    QVector<QProgressBar *> m_subjectBars;
    QProgressBar *m_moodBar = nullptr;
    QProgressBar *m_luckBar = nullptr;
    QLabel *m_statusLabel = nullptr;
    QLabel *m_eventHint = nullptr;
    QLabel *m_itemHint = nullptr;
    QPushButton *m_itemButton = nullptr;
    QTimer *m_itemTimer = nullptr;
    QTimer *m_itemExpiryTimer = nullptr;
    QTimer *m_eventTimer = nullptr;
    QVector<int> m_remainingItems;
    QVector<int> m_remainingEvents;
    int m_currentItem = -1;
    bool m_stopped = false;
};

#endif // PRESETGAMEFEATURES_H
