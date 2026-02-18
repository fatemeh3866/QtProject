#ifndef START_GAME_DIALOG_H
#define START_GAME_DIALOG_H

#include <QDialog>

class QRadioButton;
class QLineEdit;
class QSpinBox;
class QCheckBox;
class QComboBox;

struct StartGameResult {
    bool isHost = true;
    QString hostIp;
    int port = 45454;

    QString hostRolePref;
    QString starterRolePref;
    int timePerMoveSec = 0;
};

class StartGameDialog : public QDialog {
    Q_OBJECT
public:
    explicit StartGameDialog(
        const QString& gameTitle,
        const QString& role1, const QString& role2,
        QWidget* parent = nullptr
        );

    StartGameResult result() const;

private slots:
    void onModeChanged();
    void onOk();
    void onTimeToggled(bool checked);

private:
    QString m_role1;
    QString m_role2;

    QRadioButton* m_hostRadio = nullptr;
    QRadioButton* m_joinRadio = nullptr;

    QLineEdit* m_ipEdit = nullptr;
    QSpinBox* m_portSpin = nullptr;

    QComboBox* m_hostRoleCombo = nullptr;
    QComboBox* m_starterRoleCombo = nullptr;

    QCheckBox* m_timeCheck = nullptr;
    QSpinBox* m_timeSpin = nullptr;

    StartGameResult m_result;
};

#endif
