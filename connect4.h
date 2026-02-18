#ifndef CONNECT4_H
#define CONNECT4_H

#include <QString>

class Connect4 {
public:
    enum class Disc { Empty, Red, Yellow };

    static constexpr int Rows = 6;
    static constexpr int Cols = 7;

    Connect4();

    void reset();

    Disc at(int r, int c) const;

    QString serialize() const;
    bool deserialize(const QString& s);

    bool canPlay(int col) const;
    bool applyMove(int col, Disc player, int* outRow = nullptr);

    bool isBoardFull() const;
    Disc winner() const;

    static Disc opposite(Disc d);

private:
    Disc m_board[Rows][Cols];

    bool inBounds(int r, int c) const;
    Disc checkWinner() const;
};

#endif
