/* --- WaterBump.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/20/2025
------------------------------------------ */

#include "WaterBump.h"

WaterBump::WaterBump() : motor_gpio(17), m_state(false)
{
    // Constructor
    qInfo() << "Water Bump Initialized.";
    new WaterBumpAdaptor(this);
    pi = pigpio_start(nullptr, nullptr);
    if (pi < 0)
    {
        qWarning() << "Failed to initialize pigpio library!";
    }
    else
    {
        set_mode(pi, motor_gpio, PI_OUTPUT);
        gpio_write(pi, motor_gpio, PI_LOW);
        qInfo() << "Pigpio initialized successfully.";
    }

    // m_timer = new QTimer(this);
    // connect(m_timer, &QTimer::timeout, this, &WaterBump::readHardwareAndEmit);
    // m_timer->start(2100);
}

void WaterBump::readHardwareAndEmit()
{
}
bool WaterBump::getMotorState() const
{
    return m_state;
}

void WaterBump::setMotorState(bool newState)
{
    if (newState != m_state)
    {
        m_state = newState;

        if (m_state)
        {
            // turn motor on
            gpio_write(pi, motor_gpio, PI_HIGH);
        }
        else
        {
            // turn motor off
            gpio_write(pi, motor_gpio, PI_LOW);
        }

        qDebug() << "Motor signal emitted.";
        emit StateChanged(m_state);
    }
}

void WaterBump::turnON()
{
    setMotorState(true);
}

void WaterBump::turnOFF()
{
    setMotorState(false);
}

WaterBump::~WaterBump()
{
    // Destructor
    setMotorState(false); // turn off motor
    if (pi >= 0)
        pigpio_stop(pi);
    qInfo() << "Water Bump cleaned up.";
}
