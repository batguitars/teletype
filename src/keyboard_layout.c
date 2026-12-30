#include "keyboard_layout.h"

// USB HID usage IDs, defined here as this file is also built for the tests and
// the simulator where the ASF headers aren't available
#define KEY_2 0x1F
#define KEY_3 0x20
#define KEY_BACKSLASH 0x31    // next to enter, some ISO keyboards send this...
#define KEY_NON_US_HASH 0x32  // ...and others send this
#define KEY_QUOTE 0x34
#define KEY_GRAVE 0x35
#define KEY_NON_US_BACKSLASH 0x64  // next to left shift

bool keyboard_layout_char(uint8_t layout, uint8_t key, bool shift,
                          uint8_t* out) {
    if (layout != KEYBOARD_LAYOUT_UK) return false;

    switch (key) {
        case KEY_BACKSLASH:
        case KEY_NON_US_HASH: *out = shift ? '~' : '#'; return true;
        case KEY_NON_US_BACKSLASH: *out = shift ? '|' : '\\'; return true;
        default: break;
    }

    if (!shift) return false;

    switch (key) {
        case KEY_2: *out = '"'; return true;
        case KEY_3: *out = '#'; return true;  // the font doesn't have a pound
        case KEY_QUOTE: *out = '@'; return true;
        case KEY_GRAVE: *out = 0; return true;  // or a not sign
        default: return false;
    }
}

bool keyboard_layout_is_backslash(uint8_t layout, uint8_t key) {
    // always allow the US key, it doesn't have another use as a shortcut
    return key == KEY_BACKSLASH ||
           (layout == KEYBOARD_LAYOUT_UK && key == KEY_NON_US_BACKSLASH);
}
