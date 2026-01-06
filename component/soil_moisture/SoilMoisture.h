/* --- SoilMoisture.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/20/2025
------------------------------------------ */

#ifndef SOILMOISTURE_H
#define SOILMOISTURE_H

#include <QDebug>
#include <QTimer>
#include "soilmoisture_adaptor.h"
#include "../ADS1115/ADSControl.h"

// soil moisture channel
#define AIN0 0b100

// DHT sensor channel
#define AIN1 0b101

class SoilMoisture : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int threshold READ getThreshold WRITE setThreshold)
public:
    explicit SoilMoisture();

    void setThreshold(int newThreshold);
    int getThreshold(void);

    ~SoilMoisture();

public slots:
    int getSoilMoisture(void);

signals:
    void moistureLow(int currentMoisture);

private slots:
    void readHardwareAndEmit();

private:
    int file;
    float moisture = 0;
    bool wasBelowThreshold = false;
    int m_threshold = 30;
    ADSControl &ads;
    QTimer *m_timer;
};

#endif // SOILMOISTURE_H
