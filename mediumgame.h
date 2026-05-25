#ifndef MEDIUMGAME_H
#define MEDIUMGAME_H

#include <QDialog>

namespace Ui {
class MediumGame;
}

class MediumGame : public QDialog
{
    Q_OBJECT

public:
    explicit MediumGame(QWidget *parent = nullptr);
    ~MediumGame();

private:
    Ui::MediumGame *ui;
};

#endif // MEDIUMGAME_H
