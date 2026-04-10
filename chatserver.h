#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QList>
#include "clienthandler.h"

class ChatServer : public QTcpServer
{
    Q_OBJECT

public:
    explicit ChatServer(QObject *parent = nullptr);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void onJsonReceived(ClientHandler* sender, const QJsonObject& obj);
    void onClientDisconnected(ClientHandler* client);

private:
    QList<ClientHandler*> clients;
};

#endif