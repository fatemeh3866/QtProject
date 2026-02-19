#include "json_line_socket.h"

#include <QJsonDocument>
#include <QJsonParseError>

JsonLineSocket::JsonLineSocket(QTcpSocket* socket, QObject* parent)
    : QObject(parent), m_socket(socket) {
    if (!m_socket) {
        emit errorText("Socket is null.");
        return;
    }

    connect(m_socket, &QTcpSocket::readyRead, this, &JsonLineSocket::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &JsonLineSocket::onDisconnected);

#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    connect(m_socket, &QTcpSocket::errorOccurred, this, &JsonLineSocket::onSocketError);
#else

    connect(m_socket, SIGNAL(error(QAbstractSocket::SocketError)),
            this, SLOT(onSocketError(QAbstractSocket::SocketError)));
#endif
}

QTcpSocket* JsonLineSocket::socket() const { return m_socket; }

void JsonLineSocket::send(const QJsonObject& obj) {
    if (!m_socket) return;
    if (m_socket->state() != QAbstractSocket::ConnectedState) return;

    const QJsonDocument doc(obj);
    QByteArray line = doc.toJson(QJsonDocument::Compact);
    line.append('\n');
    m_socket->write(line);
}

void JsonLineSocket::onReadyRead() {
    if (!m_socket) return;

    m_buffer.append(m_socket->readAll());

    while (true) {
        const int idx = m_buffer.indexOf('\n');
        if (idx < 0) break;

        QByteArray line = m_buffer.left(idx);
        m_buffer.remove(0, idx + 1);

        line = line.trimmed();
        if (line.isEmpty()) continue;

        QJsonParseError err{};
        const QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            emit errorText("Invalid JSON received.");
            continue;
        }

        emit jsonReceived(doc.object());
    }
}

void JsonLineSocket::onDisconnected() { emit disconnected(); }

void JsonLineSocket::onSocketError(QAbstractSocket::SocketError) {
    if (!m_socket) {
        emit errorText("Socket error.");
        return;
    }
    emit errorText(m_socket->errorString());
}
