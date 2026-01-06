/* --- WaterBump.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/20/2025
------------------------------------------ */

#ifndef WATERBUMP_H
#define WATERBUMP_H

#include <QObject>
#include <QDBusConnection>
#include <QDebug>
#include <QTimer>
#include <pigpiod_if2.h>
#include "waterbump_adaptor.h"

class WaterBump : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool motorState READ getMotorState NOTIFY StateChanged)
public:
    explicit WaterBump();
    bool getMotorState() const;
    void setMotorState(bool newState);
    ~WaterBump();

signals:
    void StateChanged(bool newState);

public slots:
    void turnON();
    void turnOFF();

private slots:
    void readHardwareAndEmit();

private:
    int pi;
    int motor_gpio;
    bool m_state;
    QTimer *m_timer;
};

#endif // WATERBUMP_H
