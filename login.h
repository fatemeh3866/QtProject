#pragma once
#ifndef LOGIN_H
#define LOGIN_H
//#include<QSet>
#include <QDialog>
namespace Ui {
class login;
}
class login : public QDialog
{
    Q_OBJECT

public:
    explicit login(QWidget *parent = nullptr);
    ~login();

private slots:
    void on_log_clicked();
    void on_cancelButton_clicked();
    void on_forgotButton_clicked();

private:
    Ui::login *ui;

   // std::vector<User>*user;xv
};

#endif // LOGIN_H
