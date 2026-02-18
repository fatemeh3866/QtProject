#include "crypto_utils.h"

#include <QCryptographicHash>

namespace CryptoUtils {

QString sha256Hex(const QString& input) {
    const QByteArray bytes = input.toUtf8();
    const QByteArray hashed = QCryptographicHash::hash(bytes, QCryptographicHash::Sha256).toHex();
    return QString::fromUtf8(hashed);
}

}
