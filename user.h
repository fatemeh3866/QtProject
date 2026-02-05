#ifndef USER_H
#define USER_H
#include<QString>
class user
{
public:
   // QVector<QString>u;
    QString name;
    QString getpassword() const;
    void setpassword(QString p);
    user(/*std::vector<QString>pass,*/QString p,QString n,QString ph);
    void setphone(QString ph);
private:
    QString phone;
    QString password;
    //sdf
};

#endif // USER_H
