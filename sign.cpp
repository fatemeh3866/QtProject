#include "sign.h"
#include "ui_sign.h"
#include"user.h"
#include<QMessageBox>
#include<QCryptographicHash>
#include<QFile>
#include<QTextStream>
#include<QRegularExpression>
#include<QRegularExpressionValidator>
#include<QDebug>
//#include<vector>
//std::vector<User>user;
//  std::vector<QString>p;

sign::sign(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::sign)
{
    ui->setupUi(this);
    ui->passEdit->setPlaceholderText("Enter your password");
    ui->nameEdit->setPlaceholderText("Enter your username");
    ui->lineEdit->setPlaceholderText("Enter your name");
    ui->phoneEdit->setPlaceholderText("Enter your phone number");
    ui->emailEdit->setPlaceholderText("Enter your email");
   // QString password=ui->passEdit->text();
   // QString name=uiameEdit->text();
    QRegularExpression emailregex(
                R"((^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$))"
    );
    QRegularExpressionValidator *emailvalidator=new QRegularExpressionValidator(emailregex,this);
    ui->emailEdit->setValidator(emailvalidator);

    QRegularExpression phonregex(
                "^((\\+98|0)9\\d{9})$"
    );
    QRegularExpressionValidator *phonevalidator=new QRegularExpressionValidator(phonregex,this);
    ui->phoneEdit->setValidator(phonevalidator);

}
sign::~sign()
{
    delete ui;
};
/*int sign::getpassword(){
    return password;
}*/
  const QSet<QString>& sign::passname()
{
    const QString datafilepath="userss.txt";
    QFile file(datafilepath);
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        QMessageBox::warning(this,"Error","");
    }
    QTextStream in(&file);
    int lineNumber=1;
    while(!in.atEnd()){
        QString line=in.readLine();
         existingpassname.insert(line);
         lineNumber++;
        }
    file.close();
    return existingpassname;
}


/*void sign::name(){
    const QString datafilepath="userss.txt";
    QFile file(datafilepath);
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        QMessageBox::warning(this,"Error","");
    }
    QTextStream in(&file);
    while(!in.atEnd()){
        QString line=in.readLine().trimmed();
        if(!line.isEmpty()){
            int separatorIndex=line.indexOf(',');
            if(separatorIndex!=-1){
                QString name=line.mid(0,separatorIndex).trimmed();
                existingname.insert(name);
            }
        }
        }
     file.close();
    }*/
void sign::on_sign_2_clicked(){
    // const QSet<QString>& result=passname();
    //const QSet<QString> &result=getpn();
     const QSet<QString> &result=passname();
    /* for(
    const QString& line:result);*/
    QString username=ui->nameEdit->text();
    QString password=ui->passEdit->text();
    QByteArray passwordBytes=password.toUtf8();
    QByteArray hashedPassword=QCryptographicHash::hash(passwordBytes,QCryptographicHash::Sha256).toHex();
    QString passwordHash=QString(hashedPassword);
    QString name=ui->lineEdit->text();
    bool f=false;
    if(!(ui->emailEdit->hasAcceptableInput())){
           QMessageBox::warning(this,"Error","Wrong email");
           f=true;
    }
    QString email=ui->emailEdit->text();
    if(!(ui->phoneEdit->hasAcceptableInput())){
           QMessageBox::warning(this,"Error","Wrong phone number");
           f=true;
    }
    QString phone=ui->phoneEdit->text();
    if(password.length()<8){
        QMessageBox::warning(this,"Error","Wrong length of password");
        f=true;
    }
        for(const QString& r:result){
            if(r.contains(passwordHash)){
                f=true;
                QMessageBox::warning(this,"Error","this password already exists");
                break;
           }
        }
    //user u(password,username,phone);
   // suser.push_back(u);
        if(f==false){
    QFile file("userss.txt");
    if(file.open(QIODevice::WriteOnly|QIODevice::Append|QIODevice::Text)){
        QTextStream stream(&file);
        stream<<name<<","<<passwordHash<<","<<phone<<" \n";
        file.close();
        QMessageBox::information(this,"sign is successful","success");
     //  user u(password,username,phone);
        this->accept();
    }}
}

void sign::on_returnButton_clicked(){
    this->reject();
}
