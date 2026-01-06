#include <QCoreApplication>
#include "DHTSensor.h"
#include <QDBusConnection>

int main(int argc, char *argv[])
{
    QCoreApplication app4(argc, argv);
    DHTSensor dhtSensor;

    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerService("org.example.DHTSensor");
    bus.registerObject("/DHTSensor", &dhtSensor);

    qInfo() << "DHT Sensor Service is Running....";
    return app4.exec();
}
