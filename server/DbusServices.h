/* --- DbusServices.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/30/2025
------------------------------------------ */

#ifndef DBUSSERVICES_H
#define DBUSSERVICES_H

#include "../component/dht_sensor/dhtsensor_interface.h"
#include "../component/rain_sensor/rainsensor_interface.h"
#include "../component/soil_moisture/soilmoisture_interface.h"
#include "../component/water_bump/waterbump_interface.h"
#include <QDebug>
#include <QDBusConnection>
#include <QDBusReply>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QStringList>
#include <unistd.h>

class DbusServices : public QObject
{
    Q_OBJECT
public:
    explicit DbusServices(QObject *parent = nullptr);

    // DHT Sensor Handle
    double getTemperature();
    double getHumidity();

    // Rain Sensor Handle
    QString getRainState();

    // Soil Moisture Handle
    QString setThreshold(int newValue);
    int getThreshold();
    int getSoilMoisture();

    // Water Pump Handle
    bool getMotorState();
    bool mTurnON();
    bool mTurnOFF();

    ~DbusServices();

signals:
    // Emit DHT sensor siganls on DBUS
    void humidityChanged(double value);
    void temperatureChanged(double value);

    // Emit Rain Signals on DBUS
    void rainChanged(bool state);

    // Emit Soil Signals on DBUS
    void moistureLow(int moisture);

    // Emit Water Pump Signals on DBUS
    void motorStateChanged(bool m_state);

    // moisture changed
    void moistureChanged(int newMois);

public slots:
    // handle private signals of DHT Sensor
    void onHumidityChanged(double value);
    void onTemperatureChanged(double value);

    // Hanle private Signals of the Rain Sensor
    void onRainChanged(bool value);

    // Handle Private Signals of Soil Moisture Sensor
    void onMoistureLow(int value);

    // Handle Private Signals of Water Pump
    void onMotorStateChanged(bool state);

    // update soil moisture
    void updateSoilMoisture(void);

private:
    org::example::WaterBump *m_motor;
    org::example::SoilMoisture *m_soil;
    org::example::RainSensor *m_rain;
    org::example::DHTSensor *m_dht;
    double dbus_humidity;
    double dbus_temperature;
    bool rain_state;
    int soil_moisture;
    int threshold;
    bool motor_state;
    QTimer *m_timer;
};

#endif // DBUSSERVICES_H
