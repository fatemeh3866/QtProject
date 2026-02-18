#include "history_store.h"

#include <QFile>
#include <QTextStream>

namespace HistoryStore {

static QString toFileName(GameType type) {
    switch (type) {
    case GameType::Othello: return "history_othello.csv";
    case GameType::Connect4: return "history_connect4.csv";
    }
    return "history.csv";
}

QString filePath(GameType type) { return toFileName(type); }

static HistoryEntry parse(const QString& line) {
    HistoryEntry e;
    const auto parts = line.split(',');
    if (parts.size() >= 7) {
        e.player = parts[0].trimmed();
        e.opponent = parts[1].trimmed();
        e.playedAt = QDateTime::fromString(parts[2].trimmed(), Qt::ISODate);
        e.role = parts[3].trimmed();
        e.winner = parts[4].trimmed();
        e.playerScore = parts[5].trimmed().toInt();
        e.opponentScore = parts[6].trimmed().toInt();
    }
    return e;
}

QVector<HistoryEntry> readAll(GameType type, QString* error) {
    QVector<HistoryEntry> out;
    QFile f(filePath(type));
    if (!f.exists()) {
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) f.close();
        return out;
    }
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = "Cannot open history file.";
        return out;
    }
    QTextStream in(&f);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        const HistoryEntry e = parse(line);
        if (!e.player.isEmpty()) out.push_back(e);
    }
    f.close();
    return out;
}

bool append(GameType type, const HistoryEntry& e, QString* error) {
    QFile f(filePath(type));
    if (!f.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        if (error) *error = "Cannot write history file.";
        return false;
    }
    QTextStream out(&f);
    out << e.player << ","
        << e.opponent << ","
        << e.playedAt.toString(Qt::ISODate) << ","
        << e.role << ","
        << e.winner << ","
        << e.playerScore << ","
        << e.opponentScore
        << "\n";
    f.close();
    return true;
}

}
