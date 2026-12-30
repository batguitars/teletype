#include "device_config_tests.h"

#include <string.h>

#include "device_config.h"
#include "greatest/greatest.h"
#include "ops/op.h"
#include "scale.h"
#include "teletype.h"
#include "teletype_io.h"

extern bool device_setting_saved;  // main.c
extern scale_t last_cv_cal;        // main.c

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

// the measurements given to CV.CAL can be recovered from the calibration
TEST cv_cal_round_trip() {
    int16_t mv1v, mv3v;
    cal_data_t cal;
    init_cal_data(&cal);
    ASSERT_FALSE(cv_cal_get_mv(&cal.cv_scale[0], &mv1v, &mv3v));

    scene_state_t ss;
    ss_init(&ss);
    for (int a = 800; a <= 1200; a += 7) {
        for (int b = 2700; b <= 3300; b++) {
            command_state_t cs;
            cs_init(&cs);
            cs_push(&cs, b);
            cs_push(&cs, a);
            cs_push(&cs, 1);
            tele_ops[E_OP_CV_CAL]->get(NULL, &ss, NULL, &cs);
            ASSERT(cv_cal_get_mv(&last_cv_cal, &mv1v, &mv3v));
            ASSERT_EQ(mv1v, a);
            ASSERT_EQ(mv3v, b);
        }
    }
    PASS();
}

SUITE(device_config_suite) {
    RUN_TEST(cv_cal_round_trip);
    RUN_TEST(defaults);
    RUN_TEST(sanitise);
    RUN_TEST(set);
    RUN_TEST(ops_only_save_from_live);
}
