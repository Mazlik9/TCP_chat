#include "clienthandler.h"

#include <QJsonDocument>
#include <QDebug>

ClientHandler::ClientHandler(QTcpSocket* socket, QObject *parent)
    : QObject(parent), socket(socket)
{
    connect(socket, &QTcpSocket::readyRead,
            this, &ClientHandler::onReadyRead);

    connect(socket, &QTcpSocket::disconnected,
            this, &ClientHandler::onDisconnected);
}

QString ClientHandler::getUsername() const
{
    return username;
}

void ClientHandler::onReadyRead()
{
    QByteArray data = socket->readAll();

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(data, &err);

    if (err.error != QJsonParseError::NoError) {
        qDebug() << "JSON parse error:" << err.errorString();
        return;
    }

    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();

    processJson(obj);

    emit jsonReceived(this, obj);
}

void ClientHandler::processJson(const QJsonObject& obj)
{
    QString type = obj["type"].toString();

    if (type == "login") {
        username = obj["username"].toString();
        qDebug() << "User logged in:" << username;
    }
}

void ClientHandler::sendJson(const QJsonObject& obj)
{
    QJsonDocument doc(obj);
    socket->write(doc.toJson(QJsonDocument::Compact));
}

void ClientHandler::onDisconnected()
{
    qDebug() << "Client disconnected:" << username;

    emit disconnected(this);

    socket->deleteLater();
}