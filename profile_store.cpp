#include "profile_store.h"

#include <QFile>
#include <QTextStream>

namespace ProfileStore {

QString profilesFilePath() { return "profiles.txt"; }

static ProfileRecord parseLine(const QString& line) {
    const QStringList parts = line.split(',');
    ProfileRecord r;
    if (parts.size() >= 3) {
        r.phone = parts[0].trimmed();
        r.username = parts[1].trimmed();
        r.email = parts[2].trimmed();
    }
    return r;
}

bool findByPhone(const QString& phone, ProfileRecord* out, QString* error) {
    QFile f(profilesFilePath());
    if (!f.exists()) {
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) f.close();
        return false;
    }
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = "Cannot open profiles file.";
        return false;
    }
    QTextStream in(&f);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        const ProfileRecord r = parseLine(line);
        if (r.phone == phone) {
            if (out) *out = r;
            f.close();
            return true;
        }
    }
    f.close();
    return false;
}

bool upsert(const ProfileRecord& rec, QString* error) {
    QFile f(profilesFilePath());
    if (!f.exists()) {
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) f.close();
    }
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = "Cannot open profiles file.";
        return false;
    }

    QTextStream in(&f);
    QStringList lines;
    bool found = false;

    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        const ProfileRecord r = parseLine(line);
        if (r.phone == rec.phone) {
            found = true;
            lines << (rec.phone + "," + rec.username + "," + rec.email);
        } else {
            lines << line;
        }
    }
    f.close();

    if (!found) lines << (rec.phone + "," + rec.username + "," + rec.email);

    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        if (error) *error = "Cannot write profiles file.";
        return false;
    }
    QTextStream out(&f);
    for (const auto& l : lines) out << l << "\n";
    f.close();
    return true;
}

}
