#include "user.h"
user::user(/*std::vector<QString>pass,*/QString p,QString n):
    name(n)
{
setpassword(p);
//pass.h_back(p);
}
QString user:: getpassword() const{
    return password;
}
void user:: setpassword(QString p){
    password=p;
}
void user::setphone(QString ph){
    phone=ph;
}
