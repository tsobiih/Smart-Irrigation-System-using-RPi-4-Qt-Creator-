#include <QCoreApplication>
#include <QDBusConnection>
#include <QDebug>
#include "RainSensor.h"

int main(int argc, char *argv[])
{
    QCoreApplication app2(argc, argv);
    RainSensor rainSensor;

    QDBusConnection bus1 = QDBusConnection::sessionBus();
    bus1.registerService("org.example.RainSensor");
    bus1.registerObject("/RainSensor", &rainSensor);

    qInfo() << "Rain Sensor Service is Running....";
    return app2.exec();
}
