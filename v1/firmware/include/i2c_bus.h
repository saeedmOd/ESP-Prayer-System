#ifndef I2C_BUS_H
#define I2C_BUS_H

// Shared I2C bus (LCD backpack, optional DS3231 RTC).
// i2c_bus_begin() is idempotent and must run before any I2C device.

void i2c_bus_begin();

#endif
