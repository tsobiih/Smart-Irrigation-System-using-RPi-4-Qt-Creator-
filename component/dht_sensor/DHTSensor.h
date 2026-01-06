/* --- DHTSensor.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/20/2025
------------------------------------------ */

#ifndef DHTSENSOR_H
#define DHTSENSOR_H

#include <QObject>
#include <QDebug>
#include <pigpiod_if2.h>
#include <vector>
#include <algorithm>
#include <QTimer>
#include "dhtsensor_adaptor.h"

class DHTSensor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double temperature READ getTemperature NOTIFY temperatureChanged)
    Q_PROPERTY(double humidity READ getHumidity NOTIFY humidityChanged)
public:
    explicit DHTSensor();
    double getTemperature();
    double getHumidity();
    double getDHTSensor(int wanted);
    ~DHTSensor();

signals:
    void temperatureChanged(double currentTemp);
    void humidityChanged(double currentHumidity);

private slots:
    void readHardwareAndEmit();

private:
    int pi;
    double m_temperature;
    double m_humidity;
    int dht_gpio;
    std::vector<uint8_t> bytes;
    uint8_t currentByte = 0;
    int bitCount = 0;
    std::vector<uint32_t> pulseWidths;
    uint32_t lastTick = 0;
    QTimer *m_timer;

    static void dhtCallback(int pi, unsigned gpio, unsigned level, uint32_t tick, void *userdata);
};

#endif // DHTSENSOR_H
