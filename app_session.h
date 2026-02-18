#ifndef APP_SESSION_H
#define APP_SESSION_H

#include <QString>

namespace AppSession {

void setCurrentUser(const QString& name, const QString& passHash);
void clear();

QString name();
QString phone();
QString passHash();

QString username();
QString email();

void refreshProfile();

}
#endif
