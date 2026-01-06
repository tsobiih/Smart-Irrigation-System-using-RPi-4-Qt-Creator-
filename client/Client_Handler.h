/* --- Client_Handler.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/30/2025
------------------------------------------ */

#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>
#include <QRunnable>
#include <QThreadPool>
#include <unistd.h>
#include "../server/DbusServices.h"

class Client_Handler : public QObject, public QRunnable
{
    Q_OBJECT
public:
    explicit Client_Handler(qintptr socketDescriptor, DbusServices *m_dbus, QObject *parent = nullptr);
    void sendToClient(QString &msg);
    void run() override;
signals:
    void error(QTcpSocket::SocketError socketerror);

public slots:

private:
    qintptr m_socketDescriptor;
    DbusServices *dbus;
};

#endif // CLIENT_HANDLER_H
