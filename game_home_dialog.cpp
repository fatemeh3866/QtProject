#include "game_home_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QNetworkInterface>
#include <QTcpSocket>

#include "app_session.h"
#include "history_store.h"
#include "host_config.h"
#include "othello_server.h"
#include "connect4_server.h"
#include "start_game_dialog.h"
#include "othello_dialog.h"
#include "connect4_dialog.h"

static QString gameTitle(GameType t) { return (t == GameType::Othello) ? "Othello" : "Connect Four"; }

static QStringList localIPv4s() {
    QStringList ips;
    for (const auto& addr : QNetworkInterface::allAddresses()) {
        if (addr.protocol() == QAbstractSocket::IPv4Protocol && !addr.isLoopback()) ips << addr.toString();
    }
    if (ips.isEmpty()) ips << "127.0.0.1";
    return ips;
}

GameHomeDialog::GameHomeDialog(GameType type, QWidget* parent)
    : QDialog(parent), m_type(type) {
    setWindowTitle(gameTitle(type) + " - Home");
    setModal(true);

    auto* root = new QVBoxLayout(this);

    auto* top = new QHBoxLayout();
    top->addWidget(new QLabel("User: " + AppSession::name()));
    top->addStretch();
    root->addLayout(top);

    m_stats = new QLabel();
    root->addWidget(m_stats);

    m_table = new QTableWidget();
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({"Opponent","Date","Role","Winner","Your Score","Opp Score"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    root->addWidget(m_table);

    m_startBtn = new QPushButton("Start New Game");
    root->addWidget(m_startBtn);
    connect(m_startBtn, &QPushButton::clicked, this, &GameHomeDialog::onStart);

    loadHistory();
}

void GameHomeDialog::loadHistory() {
    QString err;
    const auto all = HistoryStore::readAll(m_type, &err);
    if (!err.isEmpty()) QMessageBox::warning(this, "Error", err);

    const QString me = AppSession::name();
    QVector<HistoryEntry> mine;
    for (const auto& e : all) if (e.player == me) mine.push_back(e);

    int wins = 0, losses = 0, draws = 0;
    int totalScore = 0;

    m_table->setRowCount(mine.size());
    for (int i = 0; i < mine.size(); i++) {
        const auto& e = mine[i];
        m_table->setItem(i, 0, new QTableWidgetItem(e.opponent));
        m_table->setItem(i, 1, new QTableWidgetItem(e.playedAt.toString("yyyy-MM-dd HH:mm")));
        m_table->setItem(i, 2, new QTableWidgetItem(e.role));
        m_table->setItem(i, 3, new QTableWidgetItem(e.winner));
        m_table->setItem(i, 4, new QTableWidgetItem(QString::number(e.playerScore)));
        m_table->setItem(i, 5, new QTableWidgetItem(QString::number(e.opponentScore)));

        totalScore += e.playerScore;
        if (e.winner == "player") wins++;
        else if (e.winner == "opponent") losses++;
        else draws++;
    }

    m_stats->setText(QString("Games: %1 | Wins: %2 | Losses: %3 | Draws: %4 | Total Score: %5")
                         .arg(mine.size()).arg(wins).arg(losses).arg(draws).arg(totalScore));
}

void GameHomeDialog::onStart() {
    if (AppSession::name().isEmpty()) {
        QMessageBox::warning(this, "Error", "No logged-in user.");
        return;
    }

    const QString role1 = (m_type == GameType::Othello) ? "BLACK" : "RED";
    const QString role2 = (m_type == GameType::Othello) ? "WHITE" : "YELLOW";

    StartGameDialog dlg(gameTitle(m_type), role1, role2, this);
    if (dlg.exec() != QDialog::Accepted) return;
    const StartGameResult r = dlg.result();

    QTcpSocket* socket = new QTcpSocket(this);
    QObject* serverHolder = nullptr;

    if (r.isHost) {
        HostConfig cfg;
        cfg.port = r.port;
        cfg.hostRolePref = r.hostRolePref;
        cfg.starterRolePref = r.starterRolePref;
        cfg.timePerMoveSec = r.timePerMoveSec;

        QString err;
        if (m_type == GameType::Othello) {
            auto* server = new OthelloServer(cfg, this);
            if (!server->start(&err)) {
                server->deleteLater();
                QMessageBox::warning(this, "Error", err);
                return;
            }
            serverHolder = server;
        } else {
            auto* server = new Connect4Server(cfg, this);
            if (!server->start(&err)) {
                server->deleteLater();
                QMessageBox::warning(this, "Error", err);
                return;
            }
            serverHolder = server;
        }

        QMessageBox::information(
            this,
            "Server Started",
            "IP های قابل نمایش برای مهمان:\n" + localIPv4s().join("\n") + "\nPort: " + QString::number(r.port)
            );

        socket->connectToHost(QHostAddress::LocalHost, static_cast<quint16>(r.port));
    } else {
        socket->connectToHost(r.hostIp, static_cast<quint16>(r.port));
    }

    if (m_type == GameType::Othello) {
        OthelloDialog game(socket, serverHolder, this);
        game.exec();
    } else {
        Connect4Dialog game(socket, serverHolder, this);
        game.exec();
    }

    if (serverHolder) serverHolder->deleteLater();
    loadHistory();
}
