#include "chatserver.h"
#include "clienthandler.h"

#include <QJsonObject>
#include <QJsonDocument>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket* socket = new QTcpSocket(this);

    if (!socket->setSocketDescriptor(socketDescriptor)) {
        delete socket;
        return;
    }

    qDebug() << "New client connected";

    ClientHandler* client = new ClientHandler(socket, this);
    clients.append(client);

    connect(client, &ClientHandler::jsonReceived,
            this, &ChatServer::onJsonReceived);

    connect(client, &ClientHandler::disconnected,
            this, &ChatServer::onClientDisconnected);
}

void ChatServer::onJsonReceived(ClientHandler* sender, const QJsonObject& obj)
{
    QString type = obj["type"].toString();

    if (type == "message") {

        QString text = obj["text"].toString();
        QString username = sender->getUsername();

        if (username.isEmpty()) {
            qDebug() << "Message from unauthenticated user";
            return;
        }

        QJsonObject response;
        response["type"] = "message";
        response["from"] = "server";
        response["text"] = "Echo: " + username + ": " + text;

        sender->sendJson(response);
    }
}

void ChatServer::onClientDisconnected(ClientHandler* client)
{
    qDebug() << "Client disconnected";
    clients.removeAll(client);
    client->deleteLater();
}