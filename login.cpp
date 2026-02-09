#include "login.h"
#include "ui_login.h"
#include"sign.h"
#include"users.h"
#include"forgot.h"
#include"welcome.h"
#include<vector>
#include<QCryptographicHash>
#include<QMessageBox>
#include<QString>
#include<QRegularExpression>
//std::vector<User>user;
login::login(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::login)
{
    ui->setupUi(this);
    ui->lineEdit->setPlaceholderText("enter your password");
    ui->nameEdit->setPlaceholderText("enter your name");

}

login::~login()
{
    delete ui;
}

void login::on_log_clicked()
{

    QString password=ui->lineEdit->text();
    QString name=ui->nameEdit->text();
    sign s;
    const QSet<QString> &result=s.passname();
    QByteArray passwordBytes=password.toUtf8();
    QByteArray hashedPassword=QCryptographicHash::hash(passwordBytes,QCryptographicHash::Sha256).toHex();
    QString passwordHash=QString(hashedPassword);
    bool f=false;
       for(const QString& r:result){
      QStringList words=r.split(QRegularExpression("[,\\s]+"),Qt::SkipEmptyParts);
        if(words.contains(passwordHash)&& words.contains(name)){
            f=true;
            QMessageBox::information(this,"login is successful","success");
             user u(password,name);
             QString n=u.name;
            Welcome dialog(this);
            dialog.exec();
            this->accept();
        }}
    if(f==false){
        QMessageBox::warning(this,"Error","Invalid password and name");
        this->reject();
    }

}


void login::on_cancelButton_clicked()
{
    this->reject();
}

void login::on_forgotButton_clicked()
{
    Forgot dialog(this);
    dialog.exec();
}
