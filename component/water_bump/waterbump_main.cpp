#include <QCoreApplication>
#include "WaterBump.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    WaterBump motor;

    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerService("org.example.WaterBump");
    bus.registerObject("/WaterBump", &motor);

    qInfo() << "Water Bump service is runnning...";
    return app.exec();
}
