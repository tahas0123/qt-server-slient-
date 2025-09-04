#ifndef MYCLIENT_H
#define MYCLIENT_H

#include <QObject>
#include <QWebSocket>
#include <QUrl>

class MyClient : public QObject
{
    Q_OBJECT

public:
    explicit MyClient(QObject *parent = nullptr);
    ~MyClient();
    void connectToServer(const QUrl &url);
    void sendMessage(const QString &message);

signals:
    void logMessage(const QString &msg);

private slots:
    void onConnected();
    void onTextMessageReceived(const QString &message);
    void onDisconnected();

private:
    QWebSocket *m_client = nullptr;
};

#endif // MYCLIENT_H
