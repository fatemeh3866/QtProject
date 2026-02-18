#ifndef CONNECT4_SERVER_H
#define CONNECT4_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTimer>

#include "host_config.h"
#include "json_line_socket.h"
#include "connect4.h"

class Connect4Server : public QObject {
    Q_OBJECT
public:
    explicit Connect4Server(const HostConfig& cfg, QObject* parent = nullptr);

    bool start(QString* error = nullptr);
    int port() const;

private slots:
    void onNewConnection();
    void onClientJson(const QJsonObject& obj);
    void onClientDisconnected();
    void onTick();

private:
    void tryStart();
    void assignRoles();
    void sendTo(JsonLineSocket* c, const QJsonObject& obj);
    void broadcast(const QJsonObject& obj);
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

    Connect4 m_game;

    QTimer m_timer;
    int m_timeLeft = 0;
};

#endif
