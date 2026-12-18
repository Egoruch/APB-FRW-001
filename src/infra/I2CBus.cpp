#include "infra/I2CBus.h"
#include "config/pins.h"
#include "config/config.h"
#include <Wire.h>

static SemaphoreHandle_t s_i2cMutex = nullptr;

void i2cBusInit() {
    if (s_i2cMutex == nullptr)
        s_i2cMutex = xSemaphoreCreateMutex();
}

bool i2cBusLock(uint32_t timeoutMs) {
    if (s_i2cMutex == nullptr) return false;
    if (timeoutMs == 0) return (xSemaphoreTake(s_i2cMutex, 0) == pdTRUE);
    return (xSemaphoreTake(s_i2cMutex, pdMS_TO_TICKS(timeoutMs)) == pdTRUE);
}

void i2cBusUnlock() {
    if (s_i2cMutex) xSemaphoreGive(s_i2cMutex);
}

bool i2cBusRecover() {
    /* A hung slave can hold SDA low, wedging the i2c-ng driver into
     * ESP_ERR_INVALID_STATE for every transaction (and surviving a CPU reboot,
     * because the slave stays powered). Standard recovery: clock SCL up to 9
     * times to make the slave release SDA, then issue a STOP. */
    Wire.end();
    delay(5);

    pinMode(PIN_I2C1_SDA, OUTPUT);
    pinMode(PIN_I2C1_SCL, OUTPUT);
    digitalWrite(PIN_I2C1_SDA, HIGH);
    digitalWrite(PIN_I2C1_SCL, HIGH);
    delay(5);

    bool sdaFree = false;
    for (int i = 0; i < 9; i++) {
        digitalWrite(PIN_I2C1_SCL, HIGH);
        delayMicroseconds(100);
        digitalWrite(PIN_I2C1_SCL, LOW);
        delayMicroseconds(100);
        /* sample SDA as input (external pull-up) then release it high again */
        pinMode(PIN_I2C1_SDA, INPUT);
        delayMicroseconds(20);
        sdaFree = (digitalRead(PIN_I2C1_SDA) == HIGH);
        pinMode(PIN_I2C1_SDA, OUTPUT);
        digitalWrite(PIN_I2C1_SDA, HIGH);
        if (sdaFree) break;
    }

    /* STOP condition: SDA low->high while SCL is high */
    digitalWrite(PIN_I2C1_SCL, HIGH);
    delayMicroseconds(100);
    digitalWrite(PIN_I2C1_SDA, LOW);
    delayMicroseconds(100);
    digitalWrite(PIN_I2C1_SDA, HIGH);
    delayMicroseconds(100);

    pinMode(PIN_I2C1_SDA, INPUT);
    pinMode(PIN_I2C1_SCL, INPUT);
    delay(5);

    Wire.begin(PIN_I2C1_SDA, PIN_I2C1_SCL, I2C_BUS_SPEED);
    delay(5);
    return sdaFree;
}
