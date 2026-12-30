#ifndef _KEYBOARD_LAYOUT_H_
#define _KEYBOARD_LAYOUT_H_

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    KEYBOARD_LAYOUT_US,
    KEYBOARD_LAYOUT_UK,
    KEYBOARD_LAYOUT_COUNT
} keyboard_layout_t;

// If `key` (a USB HID usage ID) types something different to a US keyboard then
// return true and set `out` to the character, or to 0 if the key should not
// type anything. Otherwise return false, the US character should be used.
bool keyboard_layout_char(uint8_t layout, uint8_t key, bool shift,
                          uint8_t* out);

// Is this the key with '\' printed on it?
bool keyboard_layout_is_backslash(uint8_t layout, uint8_t key);

#endif
