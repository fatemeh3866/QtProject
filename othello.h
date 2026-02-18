#ifndef OTHELLO_H
#define OTHELLO_H

#include <QString>
#include <QVector>
#include <QPair>

class Othello {
public:
    enum class Disc { Empty, Black, White };

    Othello();

    void reset();

    static constexpr int Rows = 8;
    static constexpr int Cols = 8;

    Disc at(int r, int c) const;

    QString serialize() const;
    bool deserialize(const QString& s);

    QVector<QPair<int,int>> validMoves(Disc player) const;
    bool applyMove(int r, int c, Disc player);

    bool hasMove(Disc player) const;
    bool isGameOver() const;

    int count(Disc d) const;

    static Disc opposite(Disc d);

private:
    Disc m_board[Rows][Cols];

    bool inBounds(int r, int c) const;
    QVector<QPair<int,int>> flipsForMove(int r, int c, Disc player) const;
};

#endif
