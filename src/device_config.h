#ifndef _DEVICE_CONFIG_H_
#define _DEVICE_CONFIG_H_

#include <stdbool.h>
#include <stdint.h>

// saved to flash, only add new fields to the end
typedef struct {
    uint8_t flip;
    uint8_t keyboard;       // keyboard_layout_t
    uint8_t saver;          // screensaver_style_t
    uint8_t saver_minutes;  // 0 to never start the screensaver
} device_config_t;

typedef enum {
    SCREENSAVER_BLANK,
    SCREENSAVER_TEXT,
    SCREENSAVER_STARS,
    SCREENSAVER_STYLE_COUNT
} screensaver_style_t;

typedef enum {
    DEVICE_KEYBOARD,
    DEVICE_SAVER,
    DEVICE_SAVER_MINUTES
} device_setting_t;

#define SCREENSAVER_DEFAULT_MINUTES 10
#define SCREENSAVER_MAX_MINUTES 240

void device_config_init(device_config_t* config);

// replace any invalid values with the defaults (erased flash reads as 0xFF)
void device_config_sanitise(device_config_t* config);

int16_t device_config_get(const device_config_t* config,
                          device_setting_t setting);

// Returns true if the config was changed. Unknown keyboards and screensavers
// are ignored, minutes are clamped.
bool device_config_set(device_config_t* config, device_setting_t setting,
                       int16_t value);

#endif
