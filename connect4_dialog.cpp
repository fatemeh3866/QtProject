#include "connect4_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QDateTime>

#include "app_session.h"
#include "history_store.h"

Connect4Dialog::Connect4Dialog(QTcpSocket* socket, QObject* serverHolder, QWidget* parent)
    : QDialog(parent), m_serverHolder(serverHolder) {
    setWindowTitle("Connect Four - Online");
    setModal(true);

    m_sock = new JsonLineSocket(socket, this);
    buildUi();

    connect(socket, &QTcpSocket::connected, this, &Connect4Dialog::onConnected);
    connect(m_sock, &JsonLineSocket::jsonReceived, this, &Connect4Dialog::onJson);
    connect(m_sock, &JsonLineSocket::disconnected, this, &Connect4Dialog::onDisconnected);

    if (socket->state() == QAbstractSocket::ConnectedState) onConnected();
    else m_info->setText("Connecting...");
}

QString Connect4Dialog::roleToFa(const QString& role) const {
    if (role == "RED") return "قرمز";
    if (role == "YELLOW") return "زرد";
    return role;
}

void Connect4Dialog::buildUi() {
    auto* root = new QVBoxLayout(this);

    m_info = new QLabel();
    m_turn = new QLabel();
    m_timer = new QLabel();

    root->addWidget(m_info);

    auto* row = new QHBoxLayout();
    row->addWidget(m_turn);
    row->addStretch();
    row->addWidget(m_timer);
    root->addLayout(row);

    m_grid = new QGridLayout();
    m_grid->setSpacing(2);

    QFont f;
    f.setPointSize(18);

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            auto* btn = new QPushButton();
            btn->setFixedSize(52, 52);
            btn->setFont(f);
            btn->setStyleSheet("background:#1565c0;border:1px solid #0d47a1;color:white;");
            m_grid->addWidget(btn, r, c);
            m_cells[r][c] = btn;

            connect(btn, &QPushButton::clicked, this, [this, c](){ sendMove(c); });
        }
    }
    root->addLayout(m_grid);
}

void Connect4Dialog::onConnected() {
    m_info->setText("Connected. Waiting for opponent...");
    sendHello();
}

void Connect4Dialog::sendHello() { m_sock->send(QJsonObject{{"type","hello"},{"name", AppSession::name()}}); }

void Connect4Dialog::sendMove(int col) {
    if (!m_started) return;
    if (m_nextRole != m_youRole) return;
    if (!m_game.canPlay(col)) return;
    m_sock->send(QJsonObject{{"type","move"},{"col",col}});
}

void Connect4Dialog::applyBoard(const QString& board) {
    m_game.deserialize(board);
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            const auto d = m_game.at(r,c);
            if (d == Connect4::Disc::Red) {
                m_cells[r][c]->setText(QString::fromUtf8("●"));
                m_cells[r][c]->setStyleSheet("background:#1565c0;border:1px solid #0d47a1;color:red;");
            } else if (d == Connect4::Disc::Yellow) {
                m_cells[r][c]->setText(QString::fromUtf8("●"));
                m_cells[r][c]->setStyleSheet("background:#1565c0;border:1px solid #0d47a1;color:yellow;");
            } else {
                m_cells[r][c]->setText("");
                m_cells[r][c]->setStyleSheet("background:#1565c0;border:1px solid #0d47a1;color:white;");
            }
        }
    }
}

void Connect4Dialog::setStatusText() {
    m_turn->setText("Turn: " + roleToFa(m_nextRole) + (m_nextRole == m_youRole ? " (your turn)" : ""));
    m_timer->setText(m_timeLeft > 0 ? ("Time: " + QString::number(m_timeLeft) + "s") : "Time: ∞");
}

void Connect4Dialog::onJson(const QJsonObject& obj) {
    const QString type = obj.value("type").toString();

    if (type == "start") {
        m_started = true;
        m_youRole = obj.value("youRole").toString();
        m_opponent = obj.value("opponent").toString();
        m_nextRole = obj.value("nextRole").toString();
        m_timeLeft = obj.value("timePerMove").toInt(0);
        applyBoard(obj.value("board").toString());
        m_info->setText("You: " + AppSession::name() + " (" + roleToFa(m_youRole) + ") vs " + m_opponent);
        setStatusText();
        return;
    }

    if (type == "tick") {
        m_timeLeft = obj.value("timeLeft").toInt(0);
        m_nextRole = obj.value("nextRole").toString(m_nextRole);
        setStatusText();
        return;
    }

    if (type == "state") {
        applyBoard(obj.value("board").toString());
        m_nextRole = obj.value("nextRole").toString();
        setStatusText();
        return;
    }

    if (type == "error") {
        QMessageBox::warning(this, "Error", obj.value("message").toString());
        return;
    }

    if (type == "end") {
        const QString winnerRole = obj.value("winnerRole").toString();

        QString winnerFlag = "draw";
        QString winnerText;
        if (winnerRole == "DRAW") winnerText = "Draw";
        else if (winnerRole == m_youRole) { winnerText = "You Win"; winnerFlag = "player"; }
        else if (winnerRole == "DISCONNECT") winnerText = "Disconnect";
        else { winnerText = "You Lose"; winnerFlag = "opponent"; }

        HistoryEntry he;
        he.player = AppSession::name();
        he.opponent = m_opponent;
        he.playedAt = QDateTime::currentDateTime();
        he.role = m_youRole;
        he.winner = winnerFlag;
        he.playerScore = (winnerFlag == "player") ? 1 : 0;
        he.opponentScore = (winnerFlag == "opponent") ? 1 : 0;

        HistoryStore::append(GameType::Connect4, he);

        QMessageBox::information(this, "Game End", winnerText);
        accept();
        return;
    }
}

void Connect4Dialog::onDisconnected() {
    QMessageBox::warning(this, "Disconnected", "Connection closed.");
    reject();
}
