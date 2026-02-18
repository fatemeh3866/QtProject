#ifndef OTHELLO_SERVER_H
#define OTHELLO_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTimer>

#include "host_config.h"
#include "json_line_socket.h"
#include "othello.h"

class OthelloServer : public QObject {
    Q_OBJECT
public:
    explicit OthelloServer(const HostConfig& cfg, QObject* parent = nullptr);

    bool start(QString* error = nullptr);
    int port() const;

private slots:
    void onNewConnection();
    void onClientJson(const QJsonObject& obj);
    void onClientDisconnected();
    void onTick();

private:
    void tryStart();
    void broadcast(const QJsonObject& obj);
    void sendTo(JsonLineSocket* c, const QJsonObject& obj);

    void assignRoles();
    void startGame();
    void sendState();
    void endGame(const QString& winnerRole, const QString& reason);

    bool handleMove(JsonLineSocket* sender, const QJsonObject& obj);

    QTcpServer m_server;
    HostConfig m_cfg;

    JsonLineSocket* m_clients[2] = {nullptr, nullptr};
    QString m_names[2];
    bool m_hasHello[2] = {false, false};

    QString m_role[2];
    QString m_nextRole;

    Othello m_game;

    QTimer m_timer;
    int m_timeLeft = 0;
};

#endif
