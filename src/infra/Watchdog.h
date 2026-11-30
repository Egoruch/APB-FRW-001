#pragma once
#include <esp_task_wdt.h>

/* Task watchdog helper.
 * The framework initializes the TWDT (5 s, panic) but subscribes no task.
 * These helpers reconfigure the timeout and subscribe a task to it. */
namespace wdt {

inline void init(uint32_t timeout_ms = 10000) {
    esp_task_wdt_config_t cfg = {};
    cfg.timeout_ms = timeout_ms;
    cfg.idle_core_mask = 0;
    cfg.trigger_panic = true;
    /* The framework already initializes TWDT; reconfigure it if possible,
     * otherwise initialize it ourselves. */
    if (esp_task_wdt_reconfigure(&cfg) != ESP_OK) {
        esp_task_wdt_init(&cfg);
    }
}

inline void add() {
    esp_task_wdt_add(NULL);   /* current task */
}

inline void feed() {
    esp_task_wdt_reset();
}

}  // namespace wdt
