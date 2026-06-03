#include "server.h"
//---------------------------------------------------------------------------------------
Server::Server(QObject *parent)
    : QObject{parent}
{
    connect(&server, &QTcpServer::newConnection, this, &Server::newConnection);
}
//---------------------------------------------------------------------------------------
void Server::start()
{
    if(!server.listen(QHostAddress::Any, 2020)){
        qWarning() << server.errorString();
        return;
    }
    qInfo() << "LISTENING...";
}
//---------------------------------------------------------------------------------------
void Server::newConnection()
{
    QTcpSocket* socket = server.nextPendingConnection();
    connect(socket, &QTcpSocket::disconnected, this, &Server::disconnected);
    connect(socket, &QTcpSocket::readyRead, this, &Server::readyRead);
    qInfo() << "Connection";
}
//---------------------------------------------------------------------------------------
void Server::disconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    qInfo() << "Disconnection" << socket;
    qInfo() << "Parent" << socket->parent(); //переходим в родителя потому что nextPendingConnection() дает нам новый сокет

    socket->deleteLater();
}
//---------------------------------------------------------------------------------------
void Server::readyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    qInfo() << "ReadyRead" << socket->readAll();
}
//---------------------------------------------------------------------------------------
void Server::quit()
{
    qInfo() << "CLOSE";
    server.close();
}
//---------------------------------------------------------------------------------------
