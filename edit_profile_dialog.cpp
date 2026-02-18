#include "edit_profile_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

#include "app_session.h"
#include "user_store.h"
#include "profile_store.h"
#include "crypto_utils.h"

EditProfileDialog::EditProfileDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Edit Profile");
    setModal(true);

    auto* root = new QVBoxLayout(this);

    auto addRow = [&](const QString& title, QLineEdit*& out) {
        auto* row = new QHBoxLayout();
        row->addWidget(new QLabel(title));
        out = new QLineEdit();
        row->addWidget(out);
        root->addLayout(row);
    };

    addRow("Name:", m_name);
    addRow("Phone:", m_phone);
    addRow("Username:", m_username);
    addRow("Email:", m_email);
    addRow("New Password (optional):", m_newPass);

    m_newPass->setEchoMode(QLineEdit::Password);

    QRegularExpression emailregex(R"((^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$))");
    m_email->setValidator(new QRegularExpressionValidator(emailregex, this));

    QRegularExpression phonregex("^((\\+98|0)9\\d{9})$");
    m_phone->setValidator(new QRegularExpressionValidator(phonregex, this));

    auto* btns = new QHBoxLayout();
    btns->addStretch();
    auto* save = new QPushButton("Save");
    auto* cancel = new QPushButton("Cancel");
    btns->addWidget(save);
    btns->addWidget(cancel);
    root->addLayout(btns);

    connect(save, &QPushButton::clicked, this, &EditProfileDialog::onSave);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);

    load();
}

void EditProfileDialog::load() {
    m_name->setText(AppSession::name());
    m_phone->setText(AppSession::phone());
    m_oldPhone = AppSession::phone();

    m_username->setText(AppSession::username());
    m_email->setText(AppSession::email());
}

void EditProfileDialog::onSave() {
    const QString newName = m_name->text().trimmed();
    const QString newPhone = m_phone->text().trimmed();
    const QString newUsername = m_username->text().trimmed();
    const QString newEmail = m_email->text().trimmed();
    const QString newPass = m_newPass->text();

    if (newName.isEmpty() || newPhone.isEmpty()) {
        QMessageBox::warning(this, "Error", "name and phone number shouldn't be empty.");
        return;
    }
    if (!m_phone->hasAcceptableInput()) {
        QMessageBox::warning(this, "Error", "invalid phone number.");
        return;
    }
    if (!newEmail.isEmpty() && !m_email->hasAcceptableInput()) {
        QMessageBox::warning(this, "Error", "invalid email.");
        return;
    }

    QString newPassHash;
    if (!newPass.isEmpty()) {
        if (newPass.size() < 8) {
            QMessageBox::warning(this, "Error", "password should contain at least 8 characters.");
            return;
        }
        newPassHash = CryptoUtils::sha256Hex(newPass);
        QString err;
        if (!UserStore::isPassHashUnique(newPassHash, &err)) {
            QMessageBox::warning(this, "Error", "password is already taken");
            return;
        }
    }

    QString err;
    if (!UserStore::updateByPhone(m_oldPhone, newName, newPassHash, newPhone, &err)) {
        QMessageBox::warning(this, "Error", err);
        return;
    }

    ProfileStore::upsert(ProfileRecord{newPhone, newUsername, newEmail});

    AppSession::setCurrentUser(newName, newPassHash.isEmpty() ? AppSession::passHash() : newPassHash);

    QMessageBox::information(this, "OK", "Profile updated.");
    accept();
}
