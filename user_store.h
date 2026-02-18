#ifndef USER_STORE_H
#define USER_STORE_H

#include <QString>
#include <QVector>

namespace UserStore {

struct UserRecord {
    QString name;
    QString passHash;
    QString phone;
};

QString usersFilePath();

QVector<UserRecord> readAll(QString* error = nullptr);

bool findByNameAndPassHash(
    const QString& name,
    const QString& passHash,
    UserRecord* out = nullptr,
    QString* error = nullptr
    );

bool updateByPhone(
    const QString& oldPhone,
    const QString& newName,
    const QString& newPassHash,
    const QString& newPhone,
    QString* error = nullptr
    );

bool isPassHashUnique(const QString& passHash, QString* error = nullptr);

}

#endif
