#ifndef MYSERVER_H
#define MYSERVER_H

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QList>
#include <QString>

class MyServer : public QObject
{
    Q_OBJECT
public:
    explicit MyServer(QObject *parent = nullptr);
    ~MyServer();

    bool startServer(quint16 port);

    // ✅ Updated: added optional excludeClient parameter
    void sendMessageToClients(const QString &message, QWebSocket *excludeClient = nullptr);

signals:
    void logMessage(const QString &msg);

private slots:
    void onNewConnection();
    void onTextMessageReceived(const QString &message);
    void onClientDisconnected();

private:
    QWebSocketServer *m_server;
    QList<QWebSocket *> m_clients;

    QString m_lastSentMessage;
    qint64 m_lastSendTime = 0;
};

#endif // MYSERVER_H
