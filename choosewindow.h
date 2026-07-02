#ifndef CHOOSEWINDOW_H
#define CHOOSEWINDOW_H

#include <QMainWindow> // 继承 QMainWindow

QT_BEGIN_NAMESPACE
namespace Ui {
class ChooseWindow;
}
QT_END_NAMESPACE

class ChooseWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ChooseWindow(QWidget *parent = nullptr);
    ~ChooseWindow();

private slots:
    void on_EasyButton_clicked();

    void on_MiddleButton_clicked();

    void on_HardButton_clicked();

private:
    Ui::ChooseWindow *ui;
};

#endif // CHOOSEWINDOW_H