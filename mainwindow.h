#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QTimer>
#include <QLabel>
#include <QKeyEvent>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private slots:
    void on_timer_tick();
    void on_second_tick();
    void keyPressEvent(QKeyEvent* event);

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_horizontalSlider_valueChanged(int value);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QTimer *timer;
    QTimer *secTimer;
    QLabel *field[20][20];
};
#endif // MAINWINDOW_H
