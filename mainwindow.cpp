#include<QVector>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"sign.h"
#include"users.h"
#include"login.h"
//#include"main.cpp"
#include<QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}
//User u1("123","arash");
//User u2("456","omid");
//User u3("789","donya");

void MainWindow::on_signButton_clicked()
{
    sign dialog(/*&user,auth*/this);
    dialog.exec();
}

void MainWindow::on_logButton_clicked()
{
    login dialog(/*&user,*/this);
    dialog.exec();
}
