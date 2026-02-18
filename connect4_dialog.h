#ifndef CONNECT4_DIALOG_H
#define CONNECT4_DIALOG_H

#include <QDialog>

#include "json_line_socket.h"
#include "connect4.h"

class QLabel;
class QPushButton;
class QGridLayout;

class Connect4Dialog : public QDialog {
    Q_OBJECT
public:
    explicit Connect4Dialog(QTcpSocket* socket, QObject* serverHolder, QWidget* parent = nullptr);

private slots:
    void onConnected();
    void onJson(const QJsonObject& obj);
    void onDisconnected();

private:
    void buildUi();
    void applyBoard(const QString& board);
    void setStatusText();

    void sendHello();
    void sendMove(int col);

    QString roleToFa(const QString& role) const;

    JsonLineSocket* m_sock = nullptr;
    QObject* m_serverHolder = nullptr;

    QLabel* m_info = nullptr;
    QLabel* m_turn = nullptr;
    QLabel* m_timer = nullptr;

    QGridLayout* m_grid = nullptr;
    QPushButton* m_cells[6][7]{};

    QString m_youRole;
    QString m_opponent;
    QString m_nextRole;
    int m_timeLeft = 0;

    Connect4 m_game;
    bool m_started = false;
};

#endif
