#include "forgot.h"
#include "ui_forgot.h"
#include "sign.h"
#include<QRegularExpression>
#include<QDebug>
#include<QFile>
#include<QMessageBox>
#include<QCryptographicHash>
Forgot::Forgot(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Forgot)
{
    ui->setupUi(this);
    ui->passEdit->setPlaceholderText("enter new password");
    ui->phoneEdit->setPlaceholderText("enter your phone");
}
Forgot::~Forgot()
{
    delete ui;
}
bool Forgot::changepassword(QString phone,QString newpass){
    QByteArray passwordBytes=newpass.toUtf8();
    QByteArray hashedPassword=QCryptographicHash::hash(passwordBytes,QCryptographicHash::Sha256).toHex();
    QString passwordHash=QString(hashedPassword);
    QFile file("userss.txt");
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)) return false;
    QTextStream in(&file);
    QString data;
    bool found=false;
    while(!in.atEnd()){
        QString line=in.readLine();
        QStringList p=line.split(',');
        if(p.size()==3 && p[2].trimmed()==phone.trimmed()){
            data+=p[0]+"," +passwordHash +"," +p[2].trimmed()+" \n";
            found=true;
            break;
        }
        else data+=line+" \n";
    }
    file.close();
    if(!found)
        return false;
    if(!file.open(QIODevice::WriteOnly|QIODevice::Truncate|QIODevice::Text)) return false;
    QTextStream out(&file);
    out<<data;
    file.close();
    return true;
}

void Forgot::on_okButton_clicked()
{
    QString password=ui->passEdit->text();
      QString phone=ui->phoneEdit->text();
      if(password=="" || phone==""){
            QMessageBox::warning(this,"Error","All fields must be filled");
            return;
      }
    QByteArray passwordBytes=password.toUtf8();
    QByteArray hashedPassword=QCryptographicHash::hash(passwordBytes,QCryptographicHash::Sha256).toHex();
    QString passwordHash=QString(hashedPassword);
    sign s;
    const QSet<QString> &result=s.passname();
    for(const QString& r:result){
        if(r.contains(passwordHash)){
            QMessageBox::warning(this,"Error","this password already exists");
            return;
       }
    }
    if(password.length()<8){
           QMessageBox::warning(this,"Error","Wrong length of password");
           return;
    }
    bool b=changepassword(phone,password);
   if(b){
        QMessageBox::information(this,"success","your password changed");
        this->accept();
    }
   else{
        QMessageBox::warning(this,"Error","Wrong phone number");
   }

}

void Forgot::on_cancelButton_clicked()
{
    this->reject();
}
