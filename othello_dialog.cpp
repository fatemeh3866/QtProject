#include "othello_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QDateTime>

#include "app_session.h"
#include "history_store.h"

OthelloDialog::OthelloDialog(QTcpSocket* socket, QObject* serverHolder, QWidget* parent)
    : QDialog(parent), m_serverHolder(serverHolder) {
    setWindowTitle("Othello - Online");
    setModal(true);

    m_sock = new JsonLineSocket(socket, this);
    buildUi();

    connect(socket, &QTcpSocket::connected, this, &OthelloDialog::onConnected);
    connect(m_sock, &JsonLineSocket::jsonReceived, this, &OthelloDialog::onJson);
    connect(m_sock, &JsonLineSocket::disconnected, this, &OthelloDialog::onDisconnected);

    if (socket->state() == QAbstractSocket::ConnectedState) onConnected();
    else m_info->setText("Connecting...");
}

QString OthelloDialog::roleToFa(const QString& role) const {
    if (role == "BLACK") return "black";
    if (role == "WHITE") return "white";
    return role;
}

void OthelloDialog::buildUi() {
    auto* root = new QVBoxLayout(this);

    m_info = new QLabel();
    m_turn = new QLabel();
    m_timer = new QLabel();
    m_score = new QLabel();

    root->addWidget(m_info);

    auto* row = new QHBoxLayout();
    row->addWidget(m_turn);
    row->addStretch();
    row->addWidget(m_timer);
    row->addStretch();
    row->addWidget(m_score);
    root->addLayout(row);

    m_grid = new QGridLayout();
    m_grid->setSpacing(2);

    QFont f;
    f.setPointSize(18);

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto* btn = new QPushButton();
            btn->setFixedSize(48, 48);
            btn->setFont(f);
            btn->setStyleSheet("background:#2e7d32;border:1px solid #1b5e20;");
            m_grid->addWidget(btn, r, c);
            m_cells[r][c] = btn;

            connect(btn, &QPushButton::clicked, this, [this, r, c](){ sendMove(r,c); });
        }
    }

    root->addLayout(m_grid);
}

void OthelloDialog::onConnected() {
    m_info->setText("Connected. Waiting for opponent...");
    sendHello();
}

void OthelloDialog::sendHello() { m_sock->send(QJsonObject{{"type","hello"},{"name", AppSession::name()}}); }

void OthelloDialog::sendMove(int r, int c) {
    if (!m_started) return;
    if (m_nextRole != m_youRole) return;

    const auto disc = (m_youRole == "BLACK") ? Othello::Disc::Black : Othello::Disc::White;
    const auto moves = m_game.validMoves(disc);
    bool ok = false;
    for (const auto& p : moves) if (p.first == r && p.second == c) ok = true;
    if (!ok) return;

    m_sock->send(QJsonObject{{"type","move"},{"r",r},{"c",c}});
}

void OthelloDialog::applyBoard(const QString& board) {
    m_game.deserialize(board);

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            const auto d = m_game.at(r,c);
            if (d == Othello::Disc::Black) {
                m_cells[r][c]->setText(QString::fromUtf8("●"));
                m_cells[r][c]->setStyleSheet("background:#2e7d32;color:black;border:1px solid #1b5e20;");
            } else if (d == Othello::Disc::White) {
                m_cells[r][c]->setText(QString::fromUtf8("●"));
                m_cells[r][c]->setStyleSheet("background:#2e7d32;color:white;border:1px solid #1b5e20;");
            } else {
                m_cells[r][c]->setText("");
                m_cells[r][c]->setStyleSheet("background:#2e7d32;border:1px solid #1b5e20;");
            }
        }
    }
}

void OthelloDialog::refreshHighlights() {
    if (!m_started) return;

    for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) {
            QString s = m_cells[r][c]->styleSheet();
            s.replace("border:3px solid #ffd54f;", "border:1px solid #1b5e20;");
            m_cells[r][c]->setStyleSheet(s);
        }

    if (m_nextRole != m_youRole) return;

    const auto disc = (m_youRole == "BLACK") ? Othello::Disc::Black : Othello::Disc::White;
    const auto moves = m_game.validMoves(disc);
    for (const auto& p : moves) {
        const int r = p.first, c = p.second;
        QString s = m_cells[r][c]->styleSheet();
        s.replace("border:1px solid #1b5e20;", "border:3px solid #ffd54f;");
        m_cells[r][c]->setStyleSheet(s);
    }
}

void OthelloDialog::setStatusText() {
    m_turn->setText("Turn: " + roleToFa(m_nextRole) + (m_nextRole == m_youRole ? " (your turn)" : ""));
    m_timer->setText(m_timeLeft > 0 ? ("Time: " + QString::number(m_timeLeft) + "s") : "Time: ∞");

    int b = m_lastScores.value("BLACK").toInt();
    int w = m_lastScores.value("WHITE").toInt();
    m_score->setText(QString("Score B/W: %1 / %2").arg(b).arg(w));
}

void OthelloDialog::onJson(const QJsonObject& obj) {
    const QString type = obj.value("type").toString();

    if (type == "start") {
        m_started = true;
        m_youRole = obj.value("youRole").toString();
        m_opponent = obj.value("opponent").toString();
        m_nextRole = obj.value("nextRole").toString();
        m_timeLeft = obj.value("timePerMove").toInt(0);
        applyBoard(obj.value("board").toString());
        m_info->setText("You: " + AppSession::name() + " (" + roleToFa(m_youRole) + ") vs " + m_opponent);
        refreshHighlights();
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
        m_lastScores = obj.value("scores").toObject();
        refreshHighlights();
        setStatusText();
        return;
    }

    if (type == "error") {
        QMessageBox::warning(this, "Error", obj.value("message").toString());
        return;
    }

    if (type == "end") {
        const QString winnerRole = obj.value("winnerRole").toString();
        const QJsonObject scores = obj.value("scores").toObject();
        const int b = scores.value("BLACK").toInt();
        const int w = scores.value("WHITE").toInt();

        QString winnerText;
        QString winnerFlag = "draw";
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
        if (m_youRole == "BLACK") { he.playerScore = b; he.opponentScore = w; }
        else { he.playerScore = w; he.opponentScore = b; }

        HistoryStore::append(GameType::Othello, he);

        QMessageBox::information(this, "Game End", winnerText + "\nB/W: " + QString::number(b) + "/" + QString::number(w));
        accept();
        return;
    }
}

void OthelloDialog::onDisconnected() {
    QMessageBox::warning(this, "Disconnected", "Connection closed.");
    reject();
}
