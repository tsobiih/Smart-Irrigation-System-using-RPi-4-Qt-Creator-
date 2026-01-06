/* --- DHTSensor.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/20/2025
------------------------------------------ */

#include "DHTSensor.h"

DHTSensor::DHTSensor() : m_humidity(0.0), m_temperature(0.0), dht_gpio(22)
{
    qInfo() << "DHT sensor initialized.";
    new DHTSensorAdaptor(this);
    pi = pigpio_start(nullptr, nullptr);
    if (pi < 0)
    {
        qWarning() << "Failed to initialize pigpio!";
        return;
    }

    set_mode(pi, dht_gpio, PI_OUTPUT);
    gpio_write(pi, dht_gpio, 1);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &DHTSensor::readHardwareAndEmit);
    m_timer->start(10000);
}

void DHTSensor::dhtCallback(int pi, unsigned gpio, unsigned level, uint32_t tick, void *userdata)
{
    DHTSensor *self = static_cast<DHTSensor *>(userdata);

    if (level == 1)
    {
        self->lastTick = tick;
    }
    else if (level == 0)
    {
        uint32_t width = tick - self->lastTick;
        self->pulseWidths.push_back(width);
    }
}

double DHTSensor::getDHTSensor(int wanted)
{
    pulseWidths.clear();
    bytes.clear();
    currentByte = 0;
    bitCount = 0;

    // Start signal
    callback_ex(pi, dht_gpio, EITHER_EDGE, DHTSensor::dhtCallback, this);
    set_mode(pi, dht_gpio, PI_OUTPUT);
    gpio_write(pi, dht_gpio, 0);
    time_sleep(0.018);
    gpio_write(pi, dht_gpio, 1);
    // time_sleep(0.00004);
    set_mode(pi, dht_gpio, PI_INPUT);
    time_sleep(0.05);
    callback_cancel(callback_ex(pi, dht_gpio, EITHER_EDGE, DHTSensor::dhtCallback, this));

    if (pulseWidths.size() < 40)
    {
        qWarning() << "DHT11: invalid pulse count =" << pulseWidths.size();
        return wanted ? m_humidity : m_temperature;
    }

    for (size_t i = 2; i < pulseWidths.size(); i++)
    {
        if (pulseWidths[i] > 100 || pulseWidths[i] < 15)
            continue;

        int bit = (pulseWidths[i] > 50) ? 1 : 0; // DHT11: 1 = ~70us
        currentByte = (currentByte << 1) | bit;
        bitCount++;

        if (bitCount == 8)
        {
            bytes.push_back(currentByte);
            currentByte = 0;
            bitCount = 0;
        }
    }

    double newHumidity = (double)bytes[0] + ((double)bytes[1] * 0.1);
    double newTemperature = (double)bytes[2] + ((double)bytes[3] * 0.1);

    // qDebug() << "Humidity Final:" << QString::number(newHumidity, 'f', 1) << "%";
    // qDebug() << "Temperature Final:" << QString::number(newTemperature, 'f', 1) << "C";

    if (newTemperature > 40 || newHumidity > 100)
        return wanted ? m_humidity : m_temperature;

    if (newHumidity != m_humidity)
    {
        m_humidity = newHumidity;
        qDebug() << "Humidity signal emitted!";
        emit humidityChanged(m_humidity);
    }
    if (newTemperature != m_temperature)
    {
        m_temperature = newTemperature;
        qDebug() << "Temp signal emitted!";
        emit temperatureChanged(m_temperature);
    }
    return wanted ? newHumidity : newTemperature;
}

void DHTSensor::readHardwareAndEmit()
{
    getDHTSensor(1);
}

double DHTSensor::getTemperature()
{
    return m_temperature;
}

double DHTSensor::getHumidity()
{
    return m_humidity;
}

DHTSensor::~DHTSensor()
{
    qInfo() << "DHT sensor cleaned up.";
    pigpio_stop(pi);
}
