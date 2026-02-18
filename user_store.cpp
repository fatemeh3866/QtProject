#include "user_store.h"

#include <QFile>
#include <QTextStream>

namespace UserStore {

QString usersFilePath() { return "userss.txt"; }

static UserRecord parseLine(const QString& line) {
    const QStringList parts = line.split(',');
    UserRecord r;
    if (parts.size() >= 3) {
        r.name = parts[0].trimmed();
        r.passHash = parts[1].trimmed();
        r.phone = parts[2].trimmed();
    }
    return r;
}

QVector<UserRecord> readAll(QString* error) {
    QVector<UserRecord> out;
    QFile f(usersFilePath());

    if (!f.exists()) {
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) f.close();
        return out;
    }

    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = "Cannot open users file.";
        return out;
    }

    QTextStream in(&f);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        const UserRecord r = parseLine(line);
        if (!r.name.isEmpty() && !r.passHash.isEmpty() && !r.phone.isEmpty()) out.push_back(r);
    }
    f.close();
    return out;
}

bool findByNameAndPassHash(const QString& name, const QString& passHash, UserRecord* out, QString* error) {
    const auto all = readAll(error);
    for (const auto& r : all) {
        if (r.name == name && r.passHash == passHash) {
            if (out) *out = r;
            return true;
        }
    }
    return false;
}

bool updateByPhone(const QString& oldPhone, const QString& newName, const QString& newPassHash, const QString& newPhone, QString* error) {
    QFile f(usersFilePath());
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = "Cannot open users file.";
        return false;
    }

    QTextStream in(&f);
    QStringList lines;
    bool found = false;

    while (!in.atEnd()) {
        const QString raw = in.readLine();
        const QString line = raw.trimmed();
        if (line.isEmpty()) continue;

        UserRecord r = parseLine(line);
        if (!r.phone.isEmpty() && r.phone == oldPhone) {
            found = true;
            if (!newName.isEmpty()) r.name = newName.trimmed();
            if (!newPassHash.isEmpty()) r.passHash = newPassHash.trimmed();
            if (!newPhone.isEmpty()) r.phone = newPhone.trimmed();
            lines << (r.name + "," + r.passHash + "," + r.phone);
        } else {
            lines << line;
        }
    }
    f.close();

    if (!found) {
        if (error) *error = "User not found.";
        return false;
    }

    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        if (error) *error = "Cannot write users file.";
        return false;
    }

    QTextStream out(&f);
    for (const auto& l : lines) out << l << "\n";
    f.close();
    return true;
}

bool isPassHashUnique(const QString& passHash, QString* error) {
    const auto all = readAll(error);
    for (const auto& r : all) {
        if (r.passHash == passHash) return false;
    }
    return true;
}

}
