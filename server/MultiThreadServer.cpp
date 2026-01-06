
#include "MultiThreadServer.h"

MultiThreadServer::MultiThreadServer(DbusServices *dbusRef, QObject *parent)
    : QTcpServer(parent), m_dbusRef(dbusRef)
{
    pool.setMaxThreadCount(5);
    qDebug() << "Server initialized and ready for incoming connections...";
}
void MultiThreadServer::incomingConnection(qintptr socketDescriptor)
{
    qDebug() << "New client connected with descriptor:" << socketDescriptor;

    auto *worker = new Client_Handler(socketDescriptor, m_dbusRef);
    worker->setAutoDelete(true);
    pool.start(worker);
}
