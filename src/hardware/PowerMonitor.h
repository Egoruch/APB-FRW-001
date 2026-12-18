#pragma once
#include <Arduino.h>
#include "INA226.h"
#include "measurements.h"

/* Centralized power monitoring over the INA226 rail monitors.
 * Each channel maps to a dedicated INA226; BAT is derived by the battery
 * manager (BAT = SYS + IP1 + IP2 + ELOAD). */

class PowerMonitor {
public:
    PowerMonitor();

    /* begin() probes every INA226, reports missing units. Returns number found. */
    uint8_t begin();

    /* Sample all rails into m_meas[]. Caller should hold the I2C mutex. */
    void sampleAll();

    /* Sample a single channel. Returns false when the I2C read failed (the
     * previous sample is kept instead of publishing a fake 0). */
    bool sampleChannel(PowerChannel ch);

    /* Consecutive sampleAll() passes where every present INA226 failed to
     * read (I2C error). Used by the monitor loop to trigger bus recovery. */
    uint16_t badPasses() const { return m_badPasses; }
    void clearBadPasses() { m_badPasses = 0; }

    bool present(PowerChannel ch) const        { return m_ok[ch]; }
    bool hasAll() const;                  /* every real INA226 found? */
    const PowerMeasurement &get(PowerChannel ch) const { return m_meas[ch]; }
    PowerMeasurement &get(PowerChannel ch)             { return m_meas[ch]; }

    /* reset accumulated counters of a channel to zero */
    void resetChannel(PowerChannel ch);

    /* Current smoothing: EMA + deadband, keeps display stable at low currents.
     * Enabled by default; toggled from CLI/menu. */
    void setCurrentFilter(bool on);
    bool currentFilter() const { return m_filter; }

private:
    INA226 m_ina[CH_COUNT];
    bool m_ok[CH_COUNT];
    PowerMeasurement m_meas[CH_COUNT];
    bool m_filter = true;
    float m_filtI[CH_COUNT] = {};
    bool m_filtInit[CH_COUNT] = {};
    uint16_t m_badPasses = 0;       /* consecutive fully-failed sample passes */
    static const uint8_t kAddr[CH_COUNT];
};
