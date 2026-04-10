#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"

#include <QHostAddress>
#include <QJsonDocument>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    if (!DatabaseManager::instance().init()) {
        qDebug() << "Database init failed";
    }

    server = new ChatServer(this);

    if (!server->listen(QHostAddress::Any, 1234)) {
        qDebug() << "Server failed to start";
    } else {
        qDebug() << "Server started on port 1234";
    }

    socket = new QTcpSocket(this);

    connect(socket, &QTcpSocket::connected,
            this, &MainWindow::onConnected);

    connect(socket, &QTcpSocket::readyRead,
            this, &MainWindow::onReadyRead);

    connect(ui->connectButton, &QPushButton::clicked,
            this, &MainWindow::onConnectClicked);

    connect(ui->sendButton, &QPushButton::clicked,
            this, &MainWindow::onSendClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onConnectClicked()
{
    if (socket->state() == QAbstractSocket::ConnectedState ||
        socket->state() == QAbstractSocket::ConnectingState)
    {
        qDebug() << "Already connected / connecting";
        return;
    }

    socket->connectToHost("127.0.0.1", 1234);
}

void MainWindow::onConnected()
{
    isConnected = true;

    ui->chatView->append("Connected to server");

    QJsonObject login;
    login["type"] = "login";
    login["username"] = ui->usernameInput->text();

    socket->write(QJsonDocument(login).toJson(QJsonDocument::Compact));
}

void MainWindow::onSendClicked()
{
    if (!isConnected) return;

    QJsonObject msg;
    msg["type"] = "message";
    msg["text"] = ui->messageInput->text();
    msg["from"] = ui->usernameInput->text();

    socket->write(QJsonDocument(msg).toJson(QJsonDocument::Compact));

    ui->messageInput->clear();
}

void MainWindow::onReadyRead()
{
    QByteArray data = socket->readAll();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();

    if (obj["type"].toString() == "message") {
        QString from = obj["from"].toString();
        QString text = obj["text"].toString();

        ui->chatView->append(from + ": " + text);
    }
}