/* --- ADSControl.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/26/2025
------------------------------------------ */

#include "ADSControl.h"

ADSControl::ADSControl()
{
    qInfo() << "ADS Control is initialized.";

    // open i2c bus
    file = open(I2C_DEV, O_RDWR);
    if (file < 0)
    {
        qWarning() << "Failed to open I2C bus!";
        return;
    }

    // connect to the ADS1115
    if (ioctl(file, I2C_SLAVE, ADS1115_ADDR) < 0)
    {
        qWarning() << "Failed to connect to ADS1115 !";
        close(file);
        return;
    }
}

int16_t ADSControl::readChannel(int channel)
{
    // config value of ADS1115
    uint16_t config_value = 0;
    config_value |= (1 << 15);       // signle shot conversion start
    config_value |= (channel << 12); // choose to diffrence to b between channle 0 and GND
    config_value |= (0b001 << 9);    // set gain amplifier to be +- 4.096V
    config_value |= (1 << 8);        // choose single shot mode
    config_value |= (0b100 << 5);    // set data rate to 128
    config_value |= (0b11);          // Disable comparator

    // these data should be sent byte by byte
    uint8_t config[3];
    config[0] = 0x01;                  // points to config register
    config[1] = (config_value >> 8);   // MSB first byte
    config[2] = (config_value & 0xFF); // LSB second byte

    // write configurations
    if (write(file, config, 3) != 3)
    {
        qWarning() << "Failed to write configurations.";
        return 1;
    }

    usleep(9000);

    // point to conversion register
    uint8_t conv_point[1] = {0x00};
    if (write(file, conv_point, 1) != 1)
    {
        qWarning() << "Failed to poin to conversion.";
        return 2;
    }

    uint8_t reading[2];
    if (read(file, reading, 2) != 2)
    {
        qWarning() << "Failed to read the conversion.";
        return 3;
    }

    int16_t result = (reading[0] << 8) | reading[1];

    return result;
}

ADSControl::~ADSControl()
{
    qInfo() << "ADS Control Cleaned up.";
    close(file);
}
