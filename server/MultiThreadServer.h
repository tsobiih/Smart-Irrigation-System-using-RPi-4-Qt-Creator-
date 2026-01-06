
// multithreadserver.h
#ifndef MULTITHREADSERVER_H
#define MULTITHREADSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QDebug>
#include <QThreadPool>
#include "../client/Client_Handler.h"
#include "DbusServices.h"

class MultiThreadServer : public QTcpServer
{
    Q_OBJECT
public:
    MultiThreadServer(DbusServices *dbusRef, QObject *parent = nullptr);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private:
    QThreadPool pool;
    DbusServices *m_dbusRef;
};

#endif // MULTITHREADSERVER_H
