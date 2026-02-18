#include "connect4_server.h"

#include <QRandomGenerator>

static QString discToRole(Connect4::Disc d) {
    return d == Connect4::Disc::Red ? "RED" : "YELLOW";
}
static Connect4::Disc roleToDisc(const QString& r) {
    return (r == "RED") ? Connect4::Disc::Red : Connect4::Disc::Yellow;
}

Connect4Server::Connect4Server(const HostConfig& cfg, QObject* parent)
    : QObject(parent), m_cfg(cfg) {
    connect(&m_server, &QTcpServer::newConnection, this, &Connect4Server::onNewConnection);
    connect(&m_timer, &QTimer::timeout, this, &Connect4Server::onTick);
}

bool Connect4Server::start(QString* error) {
    if (!m_server.listen(QHostAddress::Any, static_cast<quint16>(m_cfg.port))) {
        if (error) *error = m_server.errorString();
        return false;
    }
    return true;
}

int Connect4Server::port() const { return m_server.serverPort(); }

void Connect4Server::onNewConnection() {
    while (m_server.hasPendingConnections()) {
        QTcpSocket* s = m_server.nextPendingConnection();
        int idx = (m_clients[0] == nullptr) ? 0 : ((m_clients[1] == nullptr) ? 1 : -1);
        if (idx < 0) {
            s->disconnectFromHost();
            s->deleteLater();
            continue;
        }

        auto* c = new JsonLineSocket(s, this);
        m_clients[idx] = c;

        connect(c, &JsonLineSocket::jsonReceived, this, &Connect4Server::onClientJson);
        connect(c, &JsonLineSocket::disconnected, this, &Connect4Server::onClientDisconnected);

        tryStart();
    }
}

void Connect4Server::onClientJson(const QJsonObject& obj) {
    auto* senderSock = qobject_cast<JsonLineSocket*>(sender());
    if (!senderSock) return;

    const QString type = obj.value("type").toString();
    if (type == "hello") {
        const QString name = obj.value("name").toString().trimmed();
        for (int i = 0; i < 2; i++) {
            if (m_clients[i] == senderSock) {
                m_names[i] = name.isEmpty() ? QString("Player%1").arg(i+1) : name;
                m_hasHello[i] = true;
            }
        }
        tryStart();
        return;
    }

    if (type == "move") {
        if (!handleMove(senderSock, obj)) {
            sendTo(senderSock, QJsonObject{{"type","error"},{"message","Invalid move."}});
        }
        return;
    }
}

void Connect4Server::onClientDisconnected() {
    m_timer.stop();
    broadcast(QJsonObject{{"type","end"},{"winnerRole","DISCONNECT"},{"reason","A player disconnected."}});
}

void Connect4Server::tryStart() {
    if (m_clients[0] && m_clients[1] && m_hasHello[0] && m_hasHello[1]) startGame();
}

void Connect4Server::assignRoles() {
    QString hostPref = m_cfg.hostRolePref.trimmed().toUpper();
    if (hostPref.isEmpty()) hostPref = "RANDOM";

    if (hostPref == "RANDOM") {
        const bool hostRed = QRandomGenerator::global()->bounded(2) == 0;
        m_role[0] = hostRed ? "RED" : "YELLOW";
        m_role[1] = hostRed ? "YELLOW" : "RED";
    } else {
        m_role[0] = (hostPref == "YELLOW") ? "YELLOW" : "RED";
        m_role[1] = (m_role[0] == "RED") ? "YELLOW" : "RED";
    }

    QString starterPref = m_cfg.starterRolePref.trimmed().toUpper();
    if (starterPref.isEmpty()) starterPref = "RANDOM";
    if (starterPref == "RANDOM") {
        m_nextRole = (QRandomGenerator::global()->bounded(2) == 0) ? "RED" : "YELLOW";
    } else {
        m_nextRole = (starterPref == "YELLOW") ? "YELLOW" : "RED";
    }
}

void Connect4Server::sendTo(JsonLineSocket* c, const QJsonObject& obj) {
    if (!c) return;
    c->send(obj);
}

void Connect4Server::broadcast(const QJsonObject& obj) {
    sendTo(m_clients[0], obj);
    sendTo(m_clients[1], obj);
}

void Connect4Server::startGame() {
    m_game.reset();
    assignRoles();

    for (int i = 0; i < 2; i++) {
        const int opp = (i == 0) ? 1 : 0;
        QJsonObject msg{
            {"type","start"},
            {"youRole", m_role[i]},
            {"opponent", m_names[opp]},
            {"nextRole", m_nextRole},
            {"board", m_game.serialize()},
            {"timePerMove", m_cfg.timePerMoveSec}
        };
        sendTo(m_clients[i], msg);
    }

    if (m_cfg.timePerMoveSec > 0) {
        m_timeLeft = m_cfg.timePerMoveSec;
        m_timer.start(1000);
        broadcast(QJsonObject{{"type","tick"},{"timeLeft",m_timeLeft},{"nextRole",m_nextRole}});
    }

    sendState();
}

void Connect4Server::sendState() {
    broadcast(QJsonObject{
        {"type","state"},
        {"board", m_game.serialize()},
        {"nextRole", m_nextRole}
    });
}

void Connect4Server::endGame(const QString& winnerRole, const QString& reason) {
    m_timer.stop();
    QJsonObject scores;
    if (winnerRole == "DRAW") {
        scores = QJsonObject{{"RED",0},{"YELLOW",0}};
    } else {
        scores = QJsonObject{{"RED", winnerRole=="RED" ? 1 : 0},
                             {"YELLOW", winnerRole=="YELLOW" ? 1 : 0}};
    }
    broadcast(QJsonObject{
        {"type","end"},
        {"winnerRole", winnerRole},
        {"reason", reason},
        {"scores", scores}
    });
}

bool Connect4Server::handleMove(JsonLineSocket* senderSock, const QJsonObject& obj) {
    int senderIdx = -1;
    for (int i = 0; i < 2; i++) if (m_clients[i] == senderSock) senderIdx = i;
    if (senderIdx < 0) return false;

    const QString senderRole = m_role[senderIdx];
    if (senderRole != m_nextRole) return false;

    const int col = obj.value("col").toInt(-1);
    const auto disc = roleToDisc(senderRole);
    if (!m_game.applyMove(col, disc)) return false;

    const auto w = m_game.winner();
    if (w != Connect4::Disc::Empty) {
        endGame(discToRole(w), "Game finished.");
        return true;
    }
    if (m_game.isBoardFull()) {
        endGame("DRAW", "Board full.");
        return true;
    }

    m_nextRole = (senderRole == "RED") ? "YELLOW" : "RED";

    if (m_cfg.timePerMoveSec > 0) {
        m_timeLeft = m_cfg.timePerMoveSec;
        broadcast(QJsonObject{{"type","tick"},{"timeLeft",m_timeLeft},{"nextRole",m_nextRole}});
    }

    sendState();
    return true;
}

void Connect4Server::onTick() {
    if (m_cfg.timePerMoveSec <= 0) return;
    m_timeLeft--;
    broadcast(QJsonObject{{"type","tick"},{"timeLeft",m_timeLeft},{"nextRole",m_nextRole}});
    if (m_timeLeft <= 0) {
        const QString loser = m_nextRole;
        const QString winner = (loser == "RED") ? "YELLOW" : "RED";
        endGame(winner, "Time out.");
    }
}
