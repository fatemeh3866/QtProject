#ifndef JSON_LINE_SOCKET_H
#define JSON_LINE_SOCKET_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class JsonLineSocket : public QObject {
    Q_OBJECT
public:
    explicit JsonLineSocket(QTcpSocket* socket, QObject* parent = nullptr);

    QTcpSocket* socket() const;
    void send(const QJsonObject& obj);

signals:
    void jsonReceived(const QJsonObject& obj);
    void disconnected();
    void errorText(const QString& msg);

private slots:
    void onReadyRead();
    void onDisconnected();
    void onSocketError(QAbstractSocket::SocketError);

private:
    QTcpSocket* m_socket = nullptr;
    QByteArray m_buffer;
};

#endif
