#include "othello.h"

Othello::Othello() { reset(); }

void Othello::reset() {
    for (int r = 0; r < Rows; r++) for (int c = 0; c < Cols; c++) m_board[r][c] = Disc::Empty;
    m_board[3][3] = Disc::White;
    m_board[3][4] = Disc::Black;
    m_board[4][3] = Disc::Black;
    m_board[4][4] = Disc::White;
}

bool Othello::inBounds(int r, int c) const { return r >= 0 && r < Rows && c >= 0 && c < Cols; }

Othello::Disc Othello::at(int r, int c) const {
    if (!inBounds(r,c)) return Disc::Empty;
    return m_board[r][c];
}

QString Othello::serialize() const {
    QString s;
    s.reserve(Rows * Cols);
    for (int r = 0; r < Rows; r++) {
        for (int c = 0; c < Cols; c++) {
            switch (m_board[r][c]) {
            case Disc::Empty: s.push_back('0'); break;
            case Disc::Black: s.push_back('B'); break;
            case Disc::White: s.push_back('W'); break;
            }
        }
    }
    return s;
}

bool Othello::deserialize(const QString& s) {
    if (s.size() != Rows * Cols) return false;
    int idx = 0;
    for (int r = 0; r < Rows; r++) {
        for (int c = 0; c < Cols; c++) {
            const QChar ch = s[idx++];
            if (ch == '0') m_board[r][c] = Disc::Empty;
            else if (ch == 'B') m_board[r][c] = Disc::Black;
            else if (ch == 'W') m_board[r][c] = Disc::White;
            else return false;
        }
    }
    return true;
}

Othello::Disc Othello::opposite(Disc d) {
    if (d == Disc::Black) return Disc::White;
    if (d == Disc::White) return Disc::Black;
    return Disc::Empty;
}

QVector<QPair<int,int>> Othello::flipsForMove(int r, int c, Disc player) const {
    QVector<QPair<int,int>> flips;
    if (!inBounds(r,c)) return flips;
    if (m_board[r][c] != Disc::Empty) return flips;

    const Disc opp = opposite(player);
    const int drs[8] = {-1,-1,-1, 0,0, 1,1,1};
    const int dcs[8] = {-1, 0, 1,-1,1,-1,0,1};

    for (int i = 0; i < 8; i++) {
        int rr = r + drs[i];
        int cc = c + dcs[i];
        QVector<QPair<int,int>> line;
        while (inBounds(rr,cc) && m_board[rr][cc] == opp) {
            line.push_back({rr,cc});
            rr += drs[i];
            cc += dcs[i];
        }
        if (inBounds(rr,cc) && m_board[rr][cc] == player && !line.isEmpty()) flips += line;
    }

    return flips;
}

QVector<QPair<int,int>> Othello::validMoves(Disc player) const {
    QVector<QPair<int,int>> moves;
    for (int r = 0; r < Rows; r++) for (int c = 0; c < Cols; c++)
            if (!flipsForMove(r,c,player).isEmpty()) moves.push_back({r,c});
    return moves;
}

bool Othello::applyMove(int r, int c, Disc player) {
    const auto flips = flipsForMove(r,c,player);
    if (flips.isEmpty()) return false;

    m_board[r][c] = player;
    for (const auto& p : flips) m_board[p.first][p.second] = player;
    return true;
}

bool Othello::hasMove(Disc player) const { return !validMoves(player).isEmpty(); }

bool Othello::isGameOver() const {
    bool anyEmpty = false;
    for (int r = 0; r < Rows; r++) for (int c = 0; c < Cols; c++)
            if (m_board[r][c] == Disc::Empty) anyEmpty = true;

    if (!anyEmpty) return true;
    if (!hasMove(Disc::Black) && !hasMove(Disc::White)) return true;
    return false;
}

int Othello::count(Disc d) const {
    int n = 0;
    for (int r = 0; r < Rows; r++) for (int c = 0; c < Cols; c++)
            if (m_board[r][c] == d) n++;
    return n;
}
