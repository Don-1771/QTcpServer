#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>

class Server : public QObject
{
    Q_OBJECT
private:
    QTcpServer server;
public:
    explicit Server(QObject *parent = nullptr);

signals:
public slots:
    void start();
    void newConnection();
    void disconnected();
    void readyRead();
    void quit();
};

#endif // SERVER_H
