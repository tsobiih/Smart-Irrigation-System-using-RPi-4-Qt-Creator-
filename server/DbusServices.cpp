/* --- DbusServices.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/30/2025
------------------------------------------ */

#include "DbusServices.h"

#define readHumidity 1
#define readTemperature 0

DbusServices::DbusServices(QObject *parent)
    : QObject(parent), dbus_humidity(0.0f), dbus_temperature(0.0f), rain_state(false), soil_moisture(0), threshold(30), motor_state(false)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    m_dht = new org::example::DHTSensor("org.example.DHTSensor", "/DHTSensor", bus, this);
    m_motor = new org::example::WaterBump("org.example.WaterBump", "/WaterBump", bus, this);
    m_rain = new org::example::RainSensor("org.example.RainSensor", "/RainSensor", bus, this);
    m_soil = new org::example::SoilMoisture("org.example.SoilMoisture", "/SoilMoisture", bus, this);

    // Connect Apps Signals into Dbus Slots
    QObject::connect(m_dht, &org::example::DHTSensor::temperatureChanged, this, &DbusServices::onTemperatureChanged);
    QObject::connect(m_dht, &org::example::DHTSensor::humidityChanged, this, &DbusServices::onHumidityChanged);
    QObject::connect(m_rain, &OrgExampleRainSensorInterface::rainChanged, this, &DbusServices::onRainChanged);
    QObject::connect(m_motor, &OrgExampleWaterBumpInterface::StateChanged, this, &DbusServices::onMotorStateChanged);
    QObject::connect(m_soil, &OrgExampleSoilMoistureInterface::moistureLow, this, &DbusServices::onMoistureLow);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &DbusServices::updateSoilMoisture);
    m_timer->start(2300);

    qInfo() << "Dbus Services Connected to Rain, SoilMoisture and DHT Sensors and Water Pump.";
}

// DHT Sensor Handle
double DbusServices::getHumidity()
{
    return dbus_humidity;
}
double DbusServices::getTemperature()
{
    return dbus_temperature;
}

// Rain Sensor Handle
QString DbusServices::getRainState()
{
    return rain_state ? "1" : "0";
}

// Soil Moisture Handle
QString DbusServices::setThreshold(int newValue)
{
    m_soil->setThreshold(newValue);
    threshold = newValue;
    return "Threshold: " + QString::number(threshold);
}

int DbusServices::getThreshold()
{
    return threshold;
}

int DbusServices::getSoilMoisture()
{
    QDBusReply<int> reply = m_soil->getSoilMoisture();
    if (!reply.isValid())
    {
        qWarning() << "Soil Moisture: " << reply.error().message();
        return -1;
    }
    soil_moisture = reply.value();
    return reply.value();
}

// Water Pump Handle
bool DbusServices::getMotorState()
{
    return motor_state;
}

bool DbusServices::mTurnON()
{
    QDBusReply<void> reply = m_motor->turnON();
    if (reply.isValid())
    {
        return true;
    }
    qWarning() << "DBus Error (motorOn):" << reply.error().message();
    return false;
}
bool DbusServices::mTurnOFF()
{
    QDBusReply<void> reply = m_motor->turnOFF();
    if (reply.isValid())
    {
        return true;
    }
    qWarning() << "DBus Error (motorOff):" << reply.error().message();
    return false;
}
//_____________________________________________________SLOTS____________________________________________________________
// handle private signals of DHT Sensor
void DbusServices::onTemperatureChanged(double value)
{
    dbus_temperature = value;
    qDebug() << "DBus Temperature: " << dbus_temperature;
    emit temperatureChanged(dbus_temperature);
}

void DbusServices::onHumidityChanged(double value)
{
    dbus_humidity = value;
    qDebug() << "DBus Humidity: " << dbus_humidity;
    emit humidityChanged(dbus_humidity);
}

// Hanle private Signals of the Rain Sensor
void DbusServices::onRainChanged(bool value)
{
    rain_state = value;
    qDebug() << "DBus Rain State: " << rain_state;
    if (rain_state)
        mTurnOFF();
    else
    {
        if (soil_moisture < threshold)
        {
            mTurnON();
            emit moistureLow(soil_moisture);
        }
    }
    emit rainChanged(rain_state);
}

// Handle Private Signals of Soil Moisture Sensor
void DbusServices::onMoistureLow(int value)
{
    qDebug() << "[SERVER] Sending command to START Motor...";
    soil_moisture = value;
    mTurnON();
    emit moistureLow(soil_moisture);
}

// Handle Private Signals of Water Pump
void DbusServices::onMotorStateChanged(bool state)
{
    motor_state = state;
    qDebug() << "DBus Motor State: " << motor_state;
    emit motorStateChanged(motor_state);
}

void DbusServices::updateSoilMoisture(void)
{
    QDBusReply<int> reply = m_soil->getSoilMoisture();
    if (!reply.isValid())
    {
        qWarning() << "Soil Moisture: " << reply.error().message();
        return;
    }
    int soil_m = reply.value();
    if (soil_m != soil_moisture)
    {
        soil_moisture = soil_m;
        qDebug() << "Current Moisture = " << soil_moisture << "%";
        emit moistureChanged(soil_m);
    }
    if (soil_moisture > threshold)
        mTurnOFF();
}

DbusServices::~DbusServices()
{
}
