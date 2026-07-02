#ifndef GAMESTYLE_H
#define GAMESTYLE_H

#include <QString>
#include <QList>

class QDialog;
class QMainWindow;
class QPushButton;
class QWidget;

QString commonGameStyleSheet();

void resizeGameWindow(QDialog *dialog, int subjectCount);

void showGameFinishedDialog(QWidget *gameWindow,
                            const QString &title,
                            const QString &summary);

void applyPresetGameLayout(QDialog *dialog,
                           const QString &title,
                           int subjectCount,
                           const QString &modeDescription);

void applySelectionWindowStyle(QMainWindow *window,
                               const QString &title,
                               const QString &subtitle,
                               const QList<QPushButton *> &buttons);

#endif // GAMESTYLE_H
