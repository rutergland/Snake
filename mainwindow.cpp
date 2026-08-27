#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <ctime>

int posx = 1;
int posy = 3;
int posxa = 3;
int posya = 3;
int snum = 4;
int tlme = 0;
int deaths = 0;
int score = 0;
int seconds = 0;
bool hod = true;
bool stop = false;
int bar = 250;
int snake[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

QString direction = "down";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            field[i][j] = new QLabel();
            field[i][j] -> setParent(ui -> frame);
            field[i][j] -> setAlignment(Qt::AlignHCenter);
            field[i][j] -> resize(17, 17);
            field[i][j] -> move(23 + i * 22, 8 + j * 22);
            field[i][j] -> setStyleSheet("background-color: lightgray;");
        }
    }
    ui->pushButton->hide();
    ui->pushButton->raise();
    srand(time(0));
    timer = new QTimer();
    timer -> setInterval(bar);
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_tick()));
    timer -> start();

    secTimer = new QTimer();
    secTimer -> setInterval(1000);
    connect(secTimer, SIGNAL(timeout()), this, SLOT(on_second_tick()));
    secTimer -> start();
}

MainWindow::~MainWindow()
{
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            field[i][j] -> deleteLater();
        }
    }
    delete ui;
    delete timer;
    delete secTimer;
}

void MainWindow::on_timer_tick()
{
    snake[posxa][posya] = -1;
    tlme++;
    if (direction == "right") {
        if (posx >= 19) {
            posx = 0;
        }
        else {
            posx++;
        }
        hod = true;
        if (snake[posx][posy] > 0) {
            deaths++;
            timer -> stop();
            ui -> pushButton -> show();
            ui -> pushButton_2 ->setDisabled(true);
        }
    } else if (direction == "left") {
        if (posx <= 0) {
            posx = 19;
        }
        else {
            posx--;
        }
        hod = true;
        if (snake[posx][posy] > 0) {
            deaths++;
            timer -> stop();
            ui -> pushButton -> show();
            ui -> pushButton_2 ->setDisabled(true);
        }
    } else if (direction == "up") {
        if (snake[posx][posy-1] > 0) {
            deaths++;
            timer -> stop();
            ui -> pushButton -> show();
            ui -> pushButton_2 ->setDisabled(true);
        }
        if (posy < 1) {
            posy = 19;
        }
        else {
            posy--;
        }
        hod = true;
    } else if (direction == "down") {
        if (snake[posx][posy+1] > 0) {
            if(tlme > 5){
                deaths++;
                timer -> stop();
                ui -> pushButton -> show();
                ui -> pushButton_2 ->setDisabled(true);
            }
        }
        if (posy >= 19) {
            posy = 0;
        } else {
            posy++;
        }
        hod = true;
    }
    if(snake[posx][posy] == -1){
        for (int i = 0; i < 20; ++i) {
            for (int j = 0; j < 20; ++j) {
                if (snake[i][j] > 0) {
                    snake[i][j]++;
                }
            }
        }
        snum++;
        score++;
        posxa = rand()%20;
        posya = rand()%20;
        if (snake[posxa][posya] != 0) {
            posxa = rand()%20;
            posya = rand()%20;
        }
        if (snake[posxa][posya] != 0) {
            posxa = rand()%20;
            posya = rand()%20;
        }
    }
    snake[posx][posy] = snum;
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            if (snake[i][j] > 0) {
                if(snake[i][j]%2 == 0){
                    field[i][j] -> setStyleSheet("background-color: lightgreen");
                }
                else {
                    field[i][j] -> setStyleSheet("background-color: green");
                }
            }
            if (snake[i][j] == -1) {
                field[i][j] -> setStyleSheet("background-color: red");
            }
            if (snake[i][j] == 0) {
                field[i][j] -> setStyleSheet("background-color: lightgray");
            }
        }
    }

    field[posx][posy] -> setStyleSheet("background-color: darkgreen");

    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            if (snake[i][j] > 0) {
                snake[i][j]--;
            }
        }
    }

    ui -> label -> setText("Очки: " + QString::number(score));
    ui -> label_3 -> setText("Время: " + QString::number(seconds));
    ui -> label_2 -> setText("Смерти: " + QString::number(deaths));
}

void MainWindow::on_second_tick()
{
    if (!timer -> isActive()) {
        return;
    }
    seconds++;
    ui -> label_3 -> setText("Время: " + QString::number(seconds));
}

void MainWindow::keyPressEvent(QKeyEvent *event){
    if (hod == true) {
        switch (event -> key()) {
        case Qt::Key_W:
            if (direction != "down") {
                direction = "up";
            }
            break;
        case Qt::Key_S:
            if (direction != "up") {
                direction = "down";
            }
            break;
        case Qt::Key_A:
            if (direction != "right") {
                direction = "left";
            }
            break;
        case Qt::Key_D:
            if (direction != "left") {
                direction = "right";
            }
            break;
        default:
            break;
        }
        hod = false;
    }
}

void MainWindow::on_pushButton_clicked()
{
    posx = 1;
    posy = 3;
    posxa = 3;
    posya = 3;
    snum = 4;
    tlme = 0;
    seconds = 0;
    score = 0;
    hod = true;
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            snake[i][j] = 0;
        }
    }
    snake[1][1] = 1;
    snake[1][2] = 2;
    snake[1][3] = 3;
    snake[1][4] = 4;
    direction = "down";
    timer -> start();
    ui -> pushButton -> hide();
    ui -> pushButton_2 ->setEnabled(true);
}

void MainWindow::on_pushButton_2_clicked()
{
    if (stop == false) {
        timer->stop();
        stop = true;
    }
    else {
        timer->start();
        stop = false;
    }
}


void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    value = 1000 - value;
    bar = value;
    timer -> setInterval(bar);
}
