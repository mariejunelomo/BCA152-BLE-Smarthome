#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "app_ble.h"
#include "app_sw.h"
#include "app_ledattn.h"

#define TAG "switch"

/* GPIO 5 LED: shows the relay state, and is forced ON during BLE Mesh attention */

static void attn_on(void)
{
    appled_set(true);
}

static void attn_off(void)
{
    /* When attention ends, return the LED to the current relay state */
    appled_set(switch_get());
}

static void switch_set_with_led(bool status)
{
    switch_set(status);
    appled_set(status);
}

void app_main(void)
{
    init_hw();
    appled_init();

    app_ble_cb_t cbs = {
        .sw_set = switch_set_with_led,
        .sw_get = switch_get,
        .attn_on = attn_on,
        .attn_off = attn_off,
    };

    init_ble(cbs);
}