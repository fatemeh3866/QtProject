#ifndef GAME_HOME_DIALOG_H
#define GAME_HOME_DIALOG_H

#include <QDialog>

#include "history_store.h"

class QTableWidget;
class QLabel;
class QPushButton;

class GameHomeDialog : public QDialog {
    Q_OBJECT
public:
    explicit GameHomeDialog(GameType type, QWidget* parent = nullptr);

private slots:
    void onStart();

private:
    void loadHistory();

    GameType m_type;
    QTableWidget* m_table = nullptr;
    QLabel* m_stats = nullptr;
    QPushButton* m_startBtn = nullptr;
};

#endif
