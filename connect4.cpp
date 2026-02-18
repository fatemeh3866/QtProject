#include "connect4.h"

Connect4::Connect4() { reset(); }

void Connect4::reset() {
    for (int r = 0; r < Rows; r++) for (int c = 0; c < Cols; c++) m_board[r][c] = Disc::Empty;
}

bool Connect4::inBounds(int r, int c) const { return r >= 0 && r < Rows && c >= 0 && c < Cols; }

Connect4::Disc Connect4::at(int r, int c) const {
    if (!inBounds(r,c)) return Disc::Empty;
    return m_board[r][c];
}

QString Connect4::serialize() const {
    QString s;
    s.reserve(Rows * Cols);
    for (int r = 0; r < Rows; r++) {
        for (int c = 0; c < Cols; c++) {
            switch (m_board[r][c]) {
            case Disc::Empty: s.push_back('0'); break;
            case Disc::Red: s.push_back('R'); break;
            case Disc::Yellow: s.push_back('Y'); break;
            }
        }
    }
    return s;
}

bool Connect4::deserialize(const QString& s) {
    if (s.size() != Rows * Cols) return false;
    int idx = 0;
    for (int r = 0; r < Rows; r++) {
        for (int c = 0; c < Cols; c++) {
            const QChar ch = s[idx++];
            if (ch == '0') m_board[r][c] = Disc::Empty;
            else if (ch == 'R') m_board[r][c] = Disc::Red;
            else if (ch == 'Y') m_board[r][c] = Disc::Yellow;
            else return false;
        }
    }
    return true;
}

Connect4::Disc Connect4::opposite(Disc d) {
    if (d == Disc::Red) return Disc::Yellow;
    if (d == Disc::Yellow) return Disc::Red;
    return Disc::Empty;
}

bool Connect4::canPlay(int col) const {
    if (col < 0 || col >= Cols) return false;
    return m_board[0][col] == Disc::Empty;
}

bool Connect4::applyMove(int col, Disc player, int* outRow) {
    if (!canPlay(col)) return false;
    for (int r = Rows - 1; r >= 0; r--) {
        if (m_board[r][col] == Disc::Empty) {
            m_board[r][col] = player;
            if (outRow) *outRow = r;
            return true;
        }
    }
    return false;
}

bool Connect4::isBoardFull() const {
    for (int c = 0; c < Cols; c++) if (m_board[0][c] == Disc::Empty) return false;
    return true;
}

Connect4::Disc Connect4::checkWinner() const {
    auto same4 = [&](int r, int c, int dr, int dc) -> Disc {
        if (!inBounds(r, c)) return Disc::Empty;
        Disc d = m_board[r][c];
        if (d == Disc::Empty) return Disc::Empty;
        for (int k = 1; k < 4; k++) {
            int rr = r + dr*k;
            int cc = c + dc*k;
            if (!inBounds(rr,cc)) return Disc::Empty;
            if (m_board[rr][cc] != d) return Disc::Empty;
        }
        return d;
    };

    for (int r = 0; r < Rows; r++) {
        for (int c = 0; c < Cols; c++) {
            Disc w;
            w = same4(r,c,0,1);  if (w != Disc::Empty) return w;
            w = same4(r,c,1,0);  if (w != Disc::Empty) return w;
            w = same4(r,c,1,1);  if (w != Disc::Empty) return w;
            w = same4(r,c,1,-1); if (w != Disc::Empty) return w;
        }
    }
    return Disc::Empty;
}

Connect4::Disc Connect4::winner() const { return checkWinner(); }
