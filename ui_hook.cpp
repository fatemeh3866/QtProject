#include "ui_hook.h"

#include <QApplication>
#include <QDialog>
#include <QEvent>
#include <QLineEdit>
#include <QPushButton>
#include <QtCore/qglobal.h>

#include "app_session.h"
#include "crypto_utils.h"
#include "edit_profile_dialog.h"
#include "game_home_dialog.h"
#include "history_store.h"
#include "profile_store.h"

UiHook::UiHook(QObject* parent) : QObject(parent) {}

static bool alreadyHooked(QObject* o) { return o->property("_cc_hooked").toBool(); }
static void markHooked(QObject* o) { o->setProperty("_cc_hooked", true); }

bool UiHook::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() != QEvent::Show) return QObject::eventFilter(obj, event);

    auto* dlg = qobject_cast<QDialog*>(obj);
    if (!dlg) return QObject::eventFilter(obj, event);
    if (alreadyHooked(dlg)) return QObject::eventFilter(obj, event);

    const QString cls = dlg->metaObject()->className();

    if (cls == "login") {
        hookLogin(dlg);
    } else if (cls == "sign") {
        hookSign(dlg);
    } else if (cls == "Welcome") {
        hookWelcome(dlg);
    }

    markHooked(dlg);
    return QObject::eventFilter(obj, event);
}

void UiHook::hookLogin(QDialog* dlg) {
    auto* logBtn = dlg->findChild<QPushButton*>("log");
    auto* passEdit = dlg->findChild<QLineEdit*>("lineEdit");
    auto* nameEdit = dlg->findChild<QLineEdit*>("nameEdit");

    if (passEdit) passEdit->setEchoMode(QLineEdit::Password);
    if (!logBtn || !passEdit || !nameEdit) return;

    QObject::connect(logBtn, &QPushButton::clicked, dlg, [=]() {
        const QString name = nameEdit->text().trimmed();
        const QString pass = passEdit->text();
        if (name.isEmpty() || pass.isEmpty()) return;

        const QString hash = CryptoUtils::sha256Hex(pass);
        AppSession::setCurrentUser(name, hash);
    });

    QObject::connect(dlg, &QDialog::finished, dlg, [=](int result) {
        if (result != QDialog::Accepted) AppSession::clear();
    });
}

void UiHook::hookSign(QDialog* dlg) {
    auto* passEdit = dlg->findChild<QLineEdit*>("passEdit");
    if (passEdit) passEdit->setEchoMode(QLineEdit::Password);

    QObject::connect(dlg, &QDialog::finished, dlg, [=](int result) {
        if (result != QDialog::Accepted) return;

        auto* phoneEdit = dlg->findChild<QLineEdit*>("phoneEdit");
        auto* usernameEdit = dlg->findChild<QLineEdit*>("nameEdit");
        auto* emailEdit = dlg->findChild<QLineEdit*>("emailEdit");
        if (!phoneEdit || !usernameEdit || !emailEdit) return;

        const QString phone = phoneEdit->text().trimmed();
        const QString username = usernameEdit->text().trimmed();
        const QString email = emailEdit->text().trimmed();
        if (phone.isEmpty()) return;

        ProfileStore::upsert(ProfileRecord{phone, username, email});
    });
}

void UiHook::hookWelcome(QDialog* dlg) {
    auto* oneB = dlg->findChild<QPushButton*>("oneB");
    auto* twoB = dlg->findChild<QPushButton*>("twoB");
    auto* editB = dlg->findChild<QPushButton*>("editB");

    if (editB) {
        QObject::disconnect(editB, nullptr, dlg, nullptr);
        QObject::connect(editB, &QPushButton::clicked, dlg, [=]() {
            EditProfileDialog ed(dlg);
            ed.exec();
        });
    }

    if (oneB) {
        QObject::connect(oneB, &QPushButton::clicked, dlg, [=]() {
            GameHomeDialog gh(GameType::Othello, dlg);
            gh.exec();
        });
    }

    if (twoB) {
        QObject::connect(twoB, &QPushButton::clicked, dlg, [=]() {
            GameHomeDialog gh(GameType::Connect4, dlg);
            gh.exec();
        });
    }
}

static void installUiHook() {
    auto* hook = new UiHook(qApp);
    qApp->installEventFilter(hook);
}

Q_COREAPP_STARTUP_FUNCTION(installUiHook)
