#ifndef EVENT_H
#define EVENT_H

#include <QDialog>
class EasyGame;
class MediumGame;
class HardGame;
namespace Ui {
class Event;
}

class Event : public QDialog
{
    Q_OBJECT

public:
    explicit Event(EasyGame *easygame,MediumGame *mediumgame,HardGame *hardgame,QWidget *parent = nullptr);
    ~Event();
    Ui::Event *ui;

public slots:
    void on_green_clicked();
private slots:
    void on_red_clicked();
};

#endif // EVENT_H
