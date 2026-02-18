#ifndef HISTORY_STORE_H
#define HISTORY_STORE_H

#include <QString>
#include <QDateTime>
#include <QVector>

enum class GameType { Othello, Connect4 };

struct HistoryEntry {
    QString player;
    QString opponent;
    QDateTime playedAt;
    QString role;
    QString winner;
    int playerScore = 0;
    int opponentScore = 0;
};

namespace HistoryStore {

QString filePath(GameType type);

QVector<HistoryEntry> readAll(GameType type, QString* error = nullptr);

bool append(GameType type, const HistoryEntry& e, QString* error = nullptr);

}

#endif
