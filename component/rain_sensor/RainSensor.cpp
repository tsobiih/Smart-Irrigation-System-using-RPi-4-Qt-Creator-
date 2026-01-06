/* --- RainSensor.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/20/2025
------------------------------------------ */

#include "RainSensor.h"

RainSensor::RainSensor() : rain_state(false), rain_gpio(27)
{
    qInfo() << "Rain Sensor Initialized.";
    new RainSensorAdaptor(this);
    pi = pigpio_start(nullptr, nullptr);
    if (pi < 0)
    {
        qWarning() << "Failed ti initialize pigpio....";
    }
    else
    {
        set_mode(pi, rain_gpio, PI_INPUT);
        set_pull_up_down(pi, rain_gpio, PI_PUD_UP);
        qInfo() << "Pigpio initialized successfully.";
    }
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &RainSensor::readHardwareAndEmit);
    m_timer->start(2000);
}

bool RainSensor::getRainState()
{
    // true means it is not raining
    // false means it is raining
    bool newState = gpio_read(pi, rain_gpio);
    if ((!newState) != rain_state)
    {
        rain_state = !newState;
        emit rainChanged(rain_state);
    }
    return rain_state;
}

void RainSensor::readHardwareAndEmit()
{
    bool temp = getRainState();
    // qDebug() << "Sensor reading: " << temp;
}

RainSensor::~RainSensor()
{
    rain_state = false;
    if (pi >= 0)
        pigpio_stop(pi);
    qInfo() << "Rain Sensor Cleaned up.";
}
