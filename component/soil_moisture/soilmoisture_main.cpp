#include <QCoreApplication>
#include "SoilMoisture.h"

int main(int argc, char *argv[])
{
    QCoreApplication app3(argc, argv);
    SoilMoisture soil_moisture;

    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerService("org.example.SoilMoisture");
    bus.registerObject("/SoilMoisture", &soil_moisture);

    qInfo() << "Soil Sensor Service is Running...";
    return app3.exec();
}
