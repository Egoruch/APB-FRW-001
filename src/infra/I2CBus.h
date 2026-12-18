#pragma once
#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

/* Serializes access to the shared I2C bus. Every I2C transaction across all
 * tasks must be wrapped in i2cBusLock()/i2cBusUnlock() (requirement 33). */
void i2cBusInit();
bool i2cBusLock(uint32_t timeoutMs = 1000);
void i2cBusUnlock();

/* Full I2C bus recovery for a stuck line (a hung/slaving device holding SDA
 * low). Releases the driver, clocks SCL to make any slave drop SDA, issues a
 * STOP, and re-inits the driver. Returns true if SDA was released (recovered),
 * false if the line is still hard-held (needs a power cycle). */
bool i2cBusRecover();

