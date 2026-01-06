/* --- SoilMoisture.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/20/2025
------------------------------------------ */

#include "SoilMoisture.h"

SoilMoisture::SoilMoisture() : ads(ADSControl::getInstance())
{
    qInfo() << "Soil Sensor Initialized.";
    new SoilMoistureAdaptor(this);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &SoilMoisture::readHardwareAndEmit);
    m_timer->start(2200);
}

void SoilMoisture::setThreshold(int newThreshold)
{
    m_threshold = newThreshold;
}

int SoilMoisture::getThreshold(void)
{
    return m_threshold;
}

int SoilMoisture::getSoilMoisture(void)
{
    // get reading from base class!!!!!!!!!!!!!!!!!!!!!!!!!!!
    int16_t result = ads.readChannel(AIN0);

    // qDebug() << "RAW ADC Value: " << result;

    // float voltage = (result * 4.096f) / 32767.0f;
    // float moisture = 100.0f - ((voltage / 3.3f) * 100.0f);

    double mini = 13200;
    double range = 12600.0f;
    float moisture = 100.0f - (((result - mini) / range) * 100.0f);

    if (moisture < m_threshold)
    {
        if (!wasBelowThreshold)
        {
            qDebug() << "[SOIL] Moisture is LOW (" << moisture << "), sending signal!";
            emit moistureLow((int)moisture);
            wasBelowThreshold = true;
        }
    }
    else
    {
        if (wasBelowThreshold)
        {
            qDebug() << "[SOIL] Moisture is back to NORMAL.";
            wasBelowThreshold = false;
        }
    }

    return (int)moisture;
}

void SoilMoisture::readHardwareAndEmit()
{
    getSoilMoisture();
}

SoilMoisture::~SoilMoisture()
{
    qInfo() << "Soile Moisture Cleaned up.";
}
