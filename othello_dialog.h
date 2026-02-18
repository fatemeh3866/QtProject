#ifndef OTHELLO_DIALOG_H
#define OTHELLO_DIALOG_H

#include <QDialog>

#include "json_line_socket.h"
#include "othello.h"

class QLabel;
class QPushButton;
class QGridLayout;

class OthelloDialog : public QDialog {
    Q_OBJECT
public:
    explicit OthelloDialog(QTcpSocket* socket, QObject* serverHolder, QWidget* parent = nullptr);

private slots:
    void onConnected();
    void onJson(const QJsonObject& obj);
    void onDisconnected();

private:
    void buildUi();
    void applyBoard(const QString& board);
    void refreshHighlights();
    void setStatusText();

    void sendHello();
    void sendMove(int r, int c);

    QString roleToFa(const QString& role) const;

    JsonLineSocket* m_sock = nullptr;
    QObject* m_serverHolder = nullptr;

    QLabel* m_info = nullptr;
    QLabel* m_turn = nullptr;
    QLabel* m_timer = nullptr;
    QLabel* m_score = nullptr;

    QGridLayout* m_grid = nullptr;
    QPushButton* m_cells[8][8]{};

    QString m_youRole;
    QString m_opponent;
    QString m_nextRole;
    int m_timeLeft = 0;

    Othello m_game;
    QJsonObject m_lastScores;

    bool m_started = false;
};

#endif
