#include <unity.h>
#include "../../../common/logic/smarthome_logic.h"

#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#endif

void setUp(void) {}
void tearDown(void) {}

/* Relay module is active LOW: ON = 0, OFF = 1 */
static void test_relay_on_is_low(void)
{
    TEST_ASSERT_EQUAL_INT(0, relay_output_level(true));
}

static void test_relay_off_is_high(void)
{
    TEST_ASSERT_EQUAL_INT(1, relay_output_level(false));
}

/* LM393 module: dark level configurable (default 1 = HIGH when dark) */
static void test_dark_when_level_matches_dark_level_high(void)
{
    TEST_ASSERT_TRUE(light_is_dark(1, 1));
    TEST_ASSERT_FALSE(light_is_dark(0, 1));
}

static void test_dark_when_level_matches_dark_level_low(void)
{
    TEST_ASSERT_TRUE(light_is_dark(0, 0));
    TEST_ASSERT_FALSE(light_is_dark(1, 0));
}

/* Sensor should only publish when the light state changes */
static void test_state_changed_detects_change(void)
{
    TEST_ASSERT_TRUE(light_state_changed(false, true));
    TEST_ASSERT_TRUE(light_state_changed(true, false));
}

static void test_state_changed_ignores_same_state(void)
{
    TEST_ASSERT_FALSE(light_state_changed(false, false));
    TEST_ASSERT_FALSE(light_state_changed(true, true));
}

static int run_all_tests(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_relay_on_is_low);
    RUN_TEST(test_relay_off_is_high);
    RUN_TEST(test_dark_when_level_matches_dark_level_high);
    RUN_TEST(test_dark_when_level_matches_dark_level_low);
    RUN_TEST(test_state_changed_detects_change);
    RUN_TEST(test_state_changed_ignores_same_state);
    return UNITY_END();
}

#ifdef ESP_PLATFORM
void app_main(void)
{
    /* Give the serial port time to connect after the board resets */
    vTaskDelay(pdMS_TO_TICKS(2000));
    run_all_tests();
}
#else
int main(void)
{
    return run_all_tests();
}
#endif