#include "app_session.h"

#include "user_store.h"
#include "profile_store.h"

namespace AppSession {

static QString g_name;
static QString g_phone;
static QString g_passHash;
static QString g_username;
static QString g_email;

void refreshProfile() {
    g_username.clear();
    g_email.clear();
    if (g_phone.isEmpty()) return;

    ProfileRecord pr;
    if (ProfileStore::findByPhone(g_phone, &pr)) {
        g_username = pr.username;
        g_email = pr.email;
    }
}

void setCurrentUser(const QString& name, const QString& passHash) {
    g_name = name;
    g_passHash = passHash;
    g_phone.clear();

    UserStore::UserRecord ur;
    if (UserStore::findByNameAndPassHash(name, passHash, &ur)) {
        g_phone = ur.phone;
    }
    refreshProfile();
}

void clear() {
    g_name.clear();
    g_phone.clear();
    g_passHash.clear();
    g_username.clear();
    g_email.clear();
}

QString name() { return g_name; }
QString phone() { return g_phone; }
QString passHash() { return g_passHash; }
QString username() { return g_username; }
QString email() { return g_email; }

}
