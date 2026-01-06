/* --- ADSControl.h --- */

/* ------------------------------------------
Author: Tarek
Date: 11/26/2025
------------------------------------------ */

#ifndef ADSCONTROL_H
#define ADSCONTROL_H

#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <cstdint>
#include <fcntl.h>
#include <unistd.h>
#include <QDebug>

#define I2C_DEV "/dev/i2c-1"
#define ADS1115_ADDR 0x48

// singleton pattern
class ADSControl
{
public:
    static ADSControl &getInstance()
    {
        static ADSControl instance;
        return instance;
    }

    int16_t readChannel(int channel);

private:
    int file;
    ADSControl();
    ADSControl(const ADSControl &) = delete;            // remove copy constructor  "calss_name instance = previous_instanec"
    ADSControl &operator=(const ADSControl &) = delete; // remove assign operator   "previous_instanec1 = previous_instanec2"
    ~ADSControl();
};

#endif // ADSCONTROL_H
