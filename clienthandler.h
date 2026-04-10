#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class ClientHandler : public QObject
{
    Q_OBJECT

public:
    explicit ClientHandler(QTcpSocket* socket, QObject *parent = nullptr);

    QString getUsername() const;

signals:
    void jsonReceived(ClientHandler* sender, const QJsonObject& obj);

    void disconnected(ClientHandler* client);

public slots:
    void sendJson(const QJsonObject& obj);

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    QTcpSocket* socket;
    QString username;

    void processJson(const QJsonObject& obj);
};

#endif