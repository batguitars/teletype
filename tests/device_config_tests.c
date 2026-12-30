#include "device_config_tests.h"

#include <string.h>

#include "device_config.h"
#include "greatest/greatest.h"
#include "teletype.h"
#include "teletype_io.h"

extern bool device_setting_saved;  // main.c

TEST defaults() {
    device_config_t config;
    device_config_init(&config);
    ASSERT_EQ(config.flip, 0);
    ASSERT_EQ(device_config_get(&config, DEVICE_KEYBOARD), 0);
    ASSERT_EQ(device_config_get(&config, DEVICE_SAVER), 0);
    ASSERT_EQ(device_config_get(&config, DEVICE_SAVER_MINUTES), 10);
    PASS();
}

TEST sanitise() {
    device_config_t config, expected;
    device_config_init(&expected);
    memset(&config, 0xFF, sizeof(config));  // erased flash
    device_config_sanitise(&config);
    ASSERT_EQ(memcmp(&config, &expected, sizeof(config)), 0);

    // valid settings are kept
    device_config_t valid = {
        .flip = 1, .keyboard = 1, .saver = 2, .saver_minutes = 0
    };
    config = valid;
    device_config_sanitise(&config);
    ASSERT_EQ(memcmp(&config, &valid, sizeof(config)), 0);
    PASS();
}

TEST set() {
    device_config_t config;
    device_config_init(&config);

    ASSERT(device_config_set(&config, DEVICE_KEYBOARD, 1));
    ASSERT_FALSE(device_config_set(&config, DEVICE_KEYBOARD, 1));
    ASSERT_FALSE(device_config_set(&config, DEVICE_KEYBOARD, 2));
    ASSERT_FALSE(device_config_set(&config, DEVICE_KEYBOARD, -1));
    ASSERT_EQ(device_config_get(&config, DEVICE_KEYBOARD), 1);

    ASSERT(device_config_set(&config, DEVICE_SAVER, 2));
    ASSERT_FALSE(device_config_set(&config, DEVICE_SAVER, 3));
    ASSERT_FALSE(device_config_set(&config, DEVICE_SAVER, 256));
    ASSERT_EQ(device_config_get(&config, DEVICE_SAVER), 2);

    ASSERT(device_config_set(&config, DEVICE_SAVER_MINUTES, 1000));
    ASSERT_EQ(device_config_get(&config, DEVICE_SAVER_MINUTES), 240);
    ASSERT(device_config_set(&config, DEVICE_SAVER_MINUTES, -5));
    ASSERT_EQ(device_config_get(&config, DEVICE_SAVER_MINUTES), 0);
    PASS();
}

TEST run_op(char* text, uint8_t script, device_setting_t setting, int value) {
    scene_state_t ss;
    ss_init(&ss);
    exec_state_t es;
    es_init(&es);
    es_push(&es);
    es_variables(&es)->script_number = script;
    tele_command_t cmd;
    char error_msg[TELE_ERROR_MSG_LENGTH];
    ASSERT_EQ(parse(text, &cmd, error_msg), E_OK);
    ASSERT_EQ(validate(&cmd, error_msg), E_OK);
    process_command(&ss, &es, &cmd);
    ASSERT_EQm(text, device_setting_get(setting), value);
    ASSERT_EQm(text, device_setting_saved, script == LIVE_SCRIPT);
    PASS();
}

TEST ops_only_save_from_live() {
    CHECK_CALL(run_op("DEVICE.KBD 1", LIVE_SCRIPT, DEVICE_KEYBOARD, 1));
    CHECK_CALL(run_op("DEVICE.SAVER 2", METRO_SCRIPT, DEVICE_SAVER, 2));
    CHECK_CALL(
        run_op("DEVICE.SAVER.T 5", LIVE_SCRIPT, DEVICE_SAVER_MINUTES, 5));
    CHECK_CALL(run_op("DEVICE.SAVER.T 7", 0, DEVICE_SAVER_MINUTES, 7));
    // each op has its own setting
    ASSERT_EQ(device_setting_get(DEVICE_KEYBOARD), 1);
    ASSERT_EQ(device_setting_get(DEVICE_SAVER), 2);
    PASS();
}

SUITE(device_config_suite) {
    RUN_TEST(defaults);
    RUN_TEST(sanitise);
    RUN_TEST(set);
    RUN_TEST(ops_only_save_from_live);
}
