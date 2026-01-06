/* --- RainSensor.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/20/2025
------------------------------------------ */

#ifndef RAINSENSOR_H
#define RAINSENSOR_H

#include <QObject>
#include <QDebug>
#include <QTimer>
#include "pigpiod_if2.h"
#include "rainsensor_adaptor.h"

class RainSensor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool rainState READ getRainState NOTIFY rainChanged)
public:
    explicit RainSensor();
    bool getRainState();
    ~RainSensor();

signals:
    void rainChanged(bool newState);

private slots:
    void readHardwareAndEmit();

private:
    int pi;
    int rain_gpio;
    bool rain_state;
    QTimer *m_timer;
};

#endif // RAINSENSOR_H
