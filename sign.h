#ifndef SIGN_H
#define SIGN_H
#include<QSet>
#include <QDialog>
#include"user.h"
namespace Ui {
class sign;
}

class sign : public QDialog
{
    Q_OBJECT
public:
    QString username;
    explicit sign(/*std::vector<User>* users,User& user,*/ QWidget *parent = nullptr);
    ~sign();
   // void passname();
   // void name();
      const QSet<QString>& passname();
   // const QSet<QString>& getpn() const{return existingpassname;}
   // const QSet<Qtring>& getn() const{return existingname;}
      //hj
    int getpassword();
private slots:
   // std::vector<User>*user;
    void on_sign_2_clicked();
    void on_returnButton_clicked();
private:
    int password;
    Ui::sign *ui;
     QSet<QString>existingpassname;
  //  QSet<QString>existingpassword;
   // QSet<QString>existingname;
   // User& us;

};

#endif // SIGN_H
