#ifndef PROFILE_STORE_H
#define PROFILE_STORE_H

#include <QString>

struct ProfileRecord {
    QString phone;
    QString username;
    QString email;
};

namespace ProfileStore {

QString profilesFilePath();

bool findByPhone(const QString& phone, ProfileRecord* out, QString* error = nullptr);

bool upsert(const ProfileRecord& rec, QString* error = nullptr);

}
#endif
