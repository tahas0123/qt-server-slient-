#include "myclient.h"
#include <QDebug>
#include <QAbstractSocket>

MyClient::MyClient(QObject *parent) : QObject(parent), m_client(new QWebSocket)
{
    connect(m_client, &QWebSocket::connected,
            this, &MyClient::onConnected,
            Qt::UniqueConnection);

    connect(m_client, &QWebSocket::textMessageReceived,
            this, &MyClient::onTextMessageReceived,
            Qt::UniqueConnection);

    connect(m_client, &QWebSocket::disconnected,
            this, &MyClient::onDisconnected,
            Qt::UniqueConnection);
}

MyClient::~MyClient()
{
    if (m_client) {
        m_client->close();
        delete m_client;
        m_client = nullptr;
    }
}

void MyClient::connectToServer(const QUrl &url)
{
    auto st = m_client->state();
    if (st == QAbstractSocket::ConnectedState || st == QAbstractSocket::ConnectingState) {
        emit logMessage("Already connected or connecting to " + url.toString());
        return;
    }
    emit logMessage("Client connecting to " + url.toString());
    m_client->open(url);
}

void MyClient::sendMessage(const QString &message)
{
    if (m_client && m_client->isValid()) {
        // do NOT log here if you want server-driven chat-room style (server will broadcast)
        m_client->sendTextMessage(message);
    } else {
        emit logMessage("Client not connected - cannot send.");
    }
}

void MyClient::onConnected()
{
    emit logMessage("Client connected.");
}

void MyClient::onTextMessageReceived(const QString &message)
{
    // show exactly what server broadcasted (single copy)
    emit logMessage(message);
}

void MyClient::onDisconnected()
{
    emit logMessage("Client disconnected.");
}
