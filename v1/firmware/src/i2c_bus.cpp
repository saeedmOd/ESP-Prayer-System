#include "i2c_bus.h"

#include <Arduino.h>
#include <Wire.h>

#include "hardware.h"

static bool i2cStarted = false;

void i2c_bus_begin()
{
    if (i2cStarted)
    {
        return;
    }

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    i2cStarted = true;
}
