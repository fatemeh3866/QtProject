#include "start_game_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>

StartGameDialog::StartGameDialog(const QString& gameTitle, const QString& role1, const QString& role2, QWidget* parent)
    : QDialog(parent), m_role1(role1), m_role2(role2) {
    setWindowTitle(gameTitle + " - Host/Join");
    setModal(true);

    auto* root = new QVBoxLayout(this);

    auto* modeRow = new QHBoxLayout();
    m_hostRadio = new QRadioButton("Host (Create Room)");
    m_joinRadio = new QRadioButton("Guest (Join Room)");
    m_hostRadio->setChecked(true);
    modeRow->addWidget(m_hostRadio);
    modeRow->addWidget(m_joinRadio);
    root->addLayout(modeRow);

    connect(m_hostRadio, &QRadioButton::toggled, this, &StartGameDialog::onModeChanged);
    connect(m_joinRadio, &QRadioButton::toggled, this, &StartGameDialog::onModeChanged);

    auto* netRow = new QHBoxLayout();
    netRow->addWidget(new QLabel("IP:"));
    m_ipEdit = new QLineEdit();
    m_ipEdit->setPlaceholderText("Example: 192.168.1.10");
    netRow->addWidget(m_ipEdit);

    netRow->addWidget(new QLabel("Port:"));
    m_portSpin = new QSpinBox();
    m_portSpin->setRange(1024, 65535);
    m_portSpin->setValue(45454);
    netRow->addWidget(m_portSpin);
    root->addLayout(netRow);

    auto* roleRow = new QHBoxLayout();
    roleRow->addWidget(new QLabel("Host role:"));
    m_hostRoleCombo = new QComboBox();
    m_hostRoleCombo->addItem("Random", "RANDOM");
    m_hostRoleCombo->addItem(role1, role1);
    m_hostRoleCombo->addItem(role2, role2);
    roleRow->addWidget(m_hostRoleCombo);

    roleRow->addWidget(new QLabel("Starting role:"));
    m_starterRoleCombo = new QComboBox();
    m_starterRoleCombo->addItem("Random", "RANDOM");
    m_starterRoleCombo->addItem(role1, role1);
    m_starterRoleCombo->addItem(role2, role2);
    roleRow->addWidget(m_starterRoleCombo);
    root->addLayout(roleRow);

    auto* timeRow = new QHBoxLayout();
    m_timeCheck = new QCheckBox("Enable per-move time limit");
    m_timeSpin = new QSpinBox();
    m_timeSpin->setRange(5, 600);
    m_timeSpin->setValue(60);
    timeRow->addWidget(m_timeCheck);
    timeRow->addWidget(new QLabel("Seconds:"));
    timeRow->addWidget(m_timeSpin);
    root->addLayout(timeRow);

    connect(m_timeCheck, &QCheckBox::toggled, this, &StartGameDialog::onTimeToggled);

    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch();
    auto* ok = new QPushButton("OK");
    auto* cancel = new QPushButton("Cancel");
    btnRow->addWidget(ok);
    btnRow->addWidget(cancel);
    root->addLayout(btnRow);

    connect(ok, &QPushButton::clicked, this, &StartGameDialog::onOk);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);

    onModeChanged();
    onTimeToggled(false);
}

void StartGameDialog::onModeChanged() {
    const bool isHost = m_hostRadio->isChecked();
    m_ipEdit->setEnabled(!isHost);
    m_hostRoleCombo->setEnabled(isHost);
    m_starterRoleCombo->setEnabled(isHost);
    m_timeCheck->setEnabled(isHost);
    m_timeSpin->setEnabled(isHost && m_timeCheck->isChecked());
}

void StartGameDialog::onTimeToggled(bool checked) {
    m_timeSpin->setEnabled(m_hostRadio->isChecked() && checked);
}

void StartGameDialog::onOk() {
    const bool isHost = m_hostRadio->isChecked();
    const int port = m_portSpin->value();

    if (!isHost) {
        const QString ip = m_ipEdit->text().trimmed();
        if (ip.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter the host IP address.");
            return;
        }
        m_result.isHost = false;
        m_result.hostIp = ip;
        m_result.port = port;
        accept();
        return;
    }

    m_result.isHost = true;
    m_result.port = port;
    m_result.hostRolePref = m_hostRoleCombo->currentData().toString();
    m_result.starterRolePref = m_starterRoleCombo->currentData().toString();
    m_result.timePerMoveSec = m_timeCheck->isChecked() ? m_timeSpin->value() : 0;
    accept();
}

StartGameResult StartGameDialog::result() const { return m_result; }
