#include "device_config.h"

#include "keyboard_layout.h"

void device_config_init(device_config_t* config) {
    config->flip = 0;
    config->keyboard = KEYBOARD_LAYOUT_US;
    config->saver = SCREENSAVER_BLANK;
    config->saver_minutes = SCREENSAVER_DEFAULT_MINUTES;
}

void device_config_sanitise(device_config_t* config) {
    device_config_t defaults;
    device_config_init(&defaults);

    if (config->flip > 1) config->flip = defaults.flip;
    if (config->keyboard >= KEYBOARD_LAYOUT_COUNT)
        config->keyboard = defaults.keyboard;
    if (config->saver >= SCREENSAVER_STYLE_COUNT)
        config->saver = defaults.saver;
    if (config->saver_minutes > SCREENSAVER_MAX_MINUTES)
        config->saver_minutes = defaults.saver_minutes;
}

int16_t device_config_get(const device_config_t* config,
                          device_setting_t setting) {
    switch (setting) {
        case DEVICE_KEYBOARD: return config->keyboard;
        case DEVICE_SAVER: return config->saver;
        case DEVICE_SAVER_MINUTES: return config->saver_minutes;
    }
    return 0;
}

bool device_config_set(device_config_t* config, device_setting_t setting,
                       int16_t value) {
    uint8_t* field;

    switch (setting) {
        case DEVICE_KEYBOARD:
            if (value < 0 || value >= KEYBOARD_LAYOUT_COUNT) return false;
            field = &config->keyboard;
            break;
        case DEVICE_SAVER:
            if (value < 0 || value >= SCREENSAVER_STYLE_COUNT) return false;
            field = &config->saver;
            break;
        case DEVICE_SAVER_MINUTES:
            if (value < 0) value = 0;
            if (value > SCREENSAVER_MAX_MINUTES)
                value = SCREENSAVER_MAX_MINUTES;
            field = &config->saver_minutes;
            break;
        default: return false;
    }

    if (*field == value) return false;
    *field = value;
    return true;
}
