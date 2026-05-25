#ifndef HARDGAME_H
#define HARDGAME_H

#include <QDialog>

namespace Ui {
class HardGame;
}

class HardGame : public QDialog
{
    Q_OBJECT

public:
    explicit HardGame(QWidget *parent = nullptr);
    ~HardGame();

private:
    Ui::HardGame *ui;
};

#endif // HARDGAME_H
