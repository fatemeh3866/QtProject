#include "othello_server.h"

#include <QRandomGenerator>

static Othello::Disc roleToDisc(const QString& r) {
    return (r == "BLACK") ? Othello::Disc::Black : Othello::Disc::White;
}

OthelloServer::OthelloServer(const HostConfig& cfg, QObject* parent)
    : QObject(parent), m_cfg(cfg) {
    connect(&m_server, &QTcpServer::newConnection, this, &OthelloServer::onNewConnection);
    connect(&m_timer, &QTimer::timeout, this, &OthelloServer::onTick);
}

bool OthelloServer::start(QString* error) {
    if (!m_server.listen(QHostAddress::Any, static_cast<quint16>(m_cfg.port))) {
        if (error) *error = m_server.errorString();
        return false;
    }
    return true;
}

int OthelloServer::port() const { return m_server.serverPort(); }

void OthelloServer::onNewConnection() {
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

        connect(c, &JsonLineSocket::jsonReceived, this, &OthelloServer::onClientJson);
        connect(c, &JsonLineSocket::disconnected, this, &OthelloServer::onClientDisconnected);

        tryStart();
    }
}

void OthelloServer::onClientJson(const QJsonObject& obj) {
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

void OthelloServer::onClientDisconnected() {
    m_timer.stop();
    broadcast(QJsonObject{{"type","end"},{"winnerRole","DISCONNECT"},{"reason","A player disconnected."}});
}

void OthelloServer::tryStart() {
    if (m_clients[0] && m_clients[1] && m_hasHello[0] && m_hasHello[1]) startGame();
}

void OthelloServer::assignRoles() {
    QString hostPref = m_cfg.hostRolePref.trimmed().toUpper();
    if (hostPref.isEmpty()) hostPref = "RANDOM";

    if (hostPref == "RANDOM") {
        const bool hostBlack = QRandomGenerator::global()->bounded(2) == 0;
        m_role[0] = hostBlack ? "BLACK" : "WHITE";
        m_role[1] = hostBlack ? "WHITE" : "BLACK";
    } else {
        m_role[0] = (hostPref == "WHITE") ? "WHITE" : "BLACK";
        m_role[1] = (m_role[0] == "BLACK") ? "WHITE" : "BLACK";
    }

    QString starterPref = m_cfg.starterRolePref.trimmed().toUpper();
    if (starterPref.isEmpty()) starterPref = "RANDOM";
    if (starterPref == "RANDOM") {
        m_nextRole = (QRandomGenerator::global()->bounded(2) == 0) ? "BLACK" : "WHITE";
    } else {
        m_nextRole = (starterPref == "WHITE") ? "WHITE" : "BLACK";
    }
}

void OthelloServer::startGame() {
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

void OthelloServer::sendTo(JsonLineSocket* c, const QJsonObject& obj) {
    if (!c) return;
    c->send(obj);
}

void OthelloServer::broadcast(const QJsonObject& obj) {
    sendTo(m_clients[0], obj);
    sendTo(m_clients[1], obj);
}

void OthelloServer::sendState() {
    const int b = m_game.count(Othello::Disc::Black);
    const int w = m_game.count(Othello::Disc::White);

    QJsonObject scores{{"BLACK", b}, {"WHITE", w}};
    broadcast(QJsonObject{
        {"type","state"},
        {"board", m_game.serialize()},
        {"nextRole", m_nextRole},
        {"scores", scores}
    });
}

void OthelloServer::endGame(const QString& winnerRole, const QString& reason) {
    m_timer.stop();
    const int b = m_game.count(Othello::Disc::Black);
    const int w = m_game.count(Othello::Disc::White);
    QJsonObject scores{{"BLACK", b}, {"WHITE", w}};
    broadcast(QJsonObject{
        {"type","end"},
        {"winnerRole", winnerRole},
        {"reason", reason},
        {"scores", scores}
    });
}

bool OthelloServer::handleMove(JsonLineSocket* senderSock, const QJsonObject& obj) {
    int senderIdx = -1;
    for (int i = 0; i < 2; i++) if (m_clients[i] == senderSock) senderIdx = i;
    if (senderIdx < 0) return false;

    const QString senderRole = m_role[senderIdx];
    if (senderRole != m_nextRole) return false;

    const int r = obj.value("r").toInt(-1);
    const int c = obj.value("c").toInt(-1);

    const auto disc = roleToDisc(senderRole);
    if (!m_game.applyMove(r, c, disc)) return false;

    QString next = (senderRole == "BLACK") ? "WHITE" : "BLACK";
    const auto nextDisc = roleToDisc(next);
    const auto curDisc = roleToDisc(senderRole);

    if (!m_game.hasMove(nextDisc) && m_game.hasMove(curDisc)) next = senderRole;
    m_nextRole = next;

    if (m_cfg.timePerMoveSec > 0) {
        m_timeLeft = m_cfg.timePerMoveSec;
        broadcast(QJsonObject{{"type","tick"},{"timeLeft",m_timeLeft},{"nextRole",m_nextRole}});
    }

    if (m_game.isGameOver()) {
        const int b = m_game.count(Othello::Disc::Black);
        const int w = m_game.count(Othello::Disc::White);
        if (b > w) endGame("BLACK", "Game finished.");
        else if (w > b) endGame("WHITE", "Game finished.");
        else endGame("DRAW", "Game finished.");
        return true;
    }

    sendState();
    return true;
}

void OthelloServer::onTick() {
    if (m_cfg.timePerMoveSec <= 0) return;
    m_timeLeft--;
    broadcast(QJsonObject{{"type","tick"},{"timeLeft",m_timeLeft},{"nextRole",m_nextRole}});
    if (m_timeLeft <= 0) {
        const QString loser = m_nextRole;
        const QString winner = (loser == "BLACK") ? "WHITE" : "BLACK";
        endGame(winner, "Time out.");
    }
}
