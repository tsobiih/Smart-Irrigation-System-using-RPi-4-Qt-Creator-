// server_main.cpp

#include "MultiThreadServer.h"
#include "QCoreApplication"
#include "DbusServices.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    DbusServices dbusServices;
    MultiThreadServer server(&dbusServices);

    if (!server.listen(QHostAddress::Any, 5555))
    {
        qCritical() << "Server failed to start: " << server.errorString();
        return -1;
    }

    qInfo() << "Server listening on port 5555....";
    return a.exec();
}