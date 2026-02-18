#include "json_line_socket.h"

#include <QJsonDocument>

JsonLineSocket::JsonLineSocket(QTcpSocket* socket, QObject* parent)
    : QObject(parent), m_socket(socket) {
    connect(m_socket, &QTcpSocket::readyRead, this, &JsonLineSocket::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &JsonLineSocket::onDisconnected);
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::errorOccurred),
            this, &JsonLineSocket::onError);
}

QTcpSocket* JsonLineSocket::socket() const { return m_socket; }

void JsonLineSocket::send(const QJsonObject& obj) {
    const QJsonDocument doc(obj);
    QByteArray line = doc.toJson(QJsonDocument::Compact);
    line.append('\n');
    m_socket->write(line);
    m_socket->flush();
}

void JsonLineSocket::onReadyRead() {
    m_buffer.append(m_socket->readAll());

    while (true) {
        int idx = m_buffer.indexOf('\n');
        if (idx < 0) break;
        const QByteArray line = m_buffer.left(idx).trimmed();
        m_buffer.remove(0, idx + 1);
        if (line.isEmpty()) continue;

        QJsonParseError err;
        const QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            emit errorText("Invalid JSON received.");
            continue;
        }
        emit jsonReceived(doc.object());
    }
}

void JsonLineSocket::onDisconnected() { emit disconnected(); }

void JsonLineSocket::onError(QAbstractSocket::SocketError) { emit errorText(m_socket->errorString()); }
