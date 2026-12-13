#include <stdio.h>
#include <stdbool.h>
#include "../../ch9/common/logic/smarthome_logic.h"

static int passed = 0;
static int failed = 0;

static void check(bool condition, const char *name)
{
    if (condition) {
        printf("[PASS] %s\n", name);
        passed++;
    } else {
        printf("[FAIL] %s\n", name);
        failed++;
    }
}

int main(void)
{
    printf("BCA152 BLE Mesh Smart Home Unit Tests\n");
    printf("====================================\n\n");

    printf("Light Sensor Logic\n");

    check(light_is_dark(0, 0) == true,
          "LOW input indicates darkness");

    check(light_is_dark(1, 0) == false,
          "HIGH input indicates brightness");

    check(light_is_dark(1, 1) == true,
          "HIGH active darkness configuration");

    check(light_is_dark(0, 1) == false,
          "LOW input with HIGH active configuration");

    printf("\nLight State Transition Logic\n");

    check(light_state_changed(false, true),
          "Bright to dark triggers publication");

    check(light_state_changed(true, false),
          "Dark to bright triggers publication");

    check(!light_state_changed(false, false),
          "Unchanged bright state");

    check(!light_state_changed(true, true),
          "Unchanged dark state");

    printf("\nRelay Control Logic\n");

    check(relay_output_level(true) == 0,
          "Relay ON produces GPIO LOW");

    check(relay_output_level(false) == 1,
          "Relay OFF produces GPIO HIGH");

    printf("\nIntegrated Sensor and Relay Logic\n");

    check(relay_output_level(light_is_dark(0, 0)) == 0,
          "Dark input maps to relay ON");

    check(relay_output_level(light_is_dark(1, 0)) == 1,
          "Bright input maps to relay OFF");

    printf("\n====================================\n");
    printf("Total tests: %d\n", passed + failed);
    printf("Passed:      %d\n", passed);
    printf("Failed:      %d\n", failed);

    printf("Result: %s\n",
           failed == 0 ? "SUCCESS" : "FAILURE");

    return failed == 0 ? 0 : 1;
}
