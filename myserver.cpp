#include "myserver.h"
#include <QDateTime>
#include <QDebug>
#include <utility> // std::as_const

MyServer::MyServer(QObject *parent) : QObject(parent)
{
    m_server = new QWebSocketServer(QStringLiteral("My Server"),
                                    QWebSocketServer::NonSecureMode,
                                    this);

    connect(m_server, &QWebSocketServer::newConnection,
            this, &MyServer::onNewConnection,
            Qt::UniqueConnection);
}

MyServer::~MyServer()
{
    if (m_server && m_server->isListening())
        m_server->close();
    qDeleteAll(m_clients);
    m_clients.clear();
}

bool MyServer::startServer(quint16 port)
{
    if (m_server->listen(QHostAddress::Any, port)) {
        emit logMessage("Server started on port " + QString::number(port));
        return true;
    }
    emit logMessage("Failed to start server on port " + QString::number(port));
    return false;
}

void MyServer::onNewConnection()
{
    QWebSocket *client = m_server->nextPendingConnection();
    if (!client) return;

    m_clients << client;
    emit logMessage("New client connected. Total: " + QString::number(m_clients.size()));

    connect(client, &QWebSocket::textMessageReceived,
            this, &MyServer::onTextMessageReceived,
            Qt::UniqueConnection);

    connect(client, &QWebSocket::disconnected,
            this, &MyServer::onClientDisconnected,
            Qt::UniqueConnection);
}

void MyServer::onTextMessageReceived(const QString &message)
{
    QWebSocket *senderClient = qobject_cast<QWebSocket *>(sender());
    if (!senderClient) return;

    emit logMessage("Server received: " + message);

    // Broadcast to all except the sender
    sendMessageToClients(message, senderClient);
}

void MyServer::onClientDisconnected()
{
    QWebSocket *client = qobject_cast<QWebSocket *>(sender());
    if (client) {
        m_clients.removeAll(client);
        client->deleteLater();
        emit logMessage("Client disconnected. Total: " + QString::number(m_clients.size()));
    }
}

void MyServer::sendMessageToClients(const QString &message, QWebSocket *excludeClient)
{
    emit logMessage("Server broadcasting: " + message);
    qDebug() << "[MyServer] Broadcasting message to" << m_clients.size()
             << "clients (excluding sender):" << message;

    for (QWebSocket *c : std::as_const(m_clients)) {
        if (c && c->isValid() && c != excludeClient) {
            c->sendTextMessage(message);
        }
    }
}
