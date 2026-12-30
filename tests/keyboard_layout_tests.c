#include "keyboard_layout_tests.h"

#include "greatest/greatest.h"
#include "keyboard_layout.h"

TEST us_never_overrides() {
    for (int key = 0; key < 256; key++) {
        uint8_t c;
        ASSERT_FALSE(keyboard_layout_char(KEYBOARD_LAYOUT_US, key, false, &c));
        ASSERT_FALSE(keyboard_layout_char(KEYBOARD_LAYOUT_US, key, true, &c));
        ASSERT_EQ(keyboard_layout_is_backslash(KEYBOARD_LAYOUT_US, key),
                  key == 0x31);
    }
    PASS();
}

TEST uk_overrides() {
    // key, unshifted, shifted: -1 if it's the same as US
    const int expected[][3] = { { 0x1F, -1, '"' },  { 0x20, -1, '#' },
                                { 0x31, '#', '~' }, { 0x32, '#', '~' },
                                { 0x34, -1, '@' },  { 0x35, -1, 0 },
                                { 0x64, '\\', '|' } };
    const size_t count = sizeof(expected) / sizeof(expected[0]);

    for (int key = 0; key < 256; key++) {
        int want[2] = { -1, -1 };
        for (size_t i = 0; i < count; i++) {
            if (expected[i][0] != key) continue;
            want[0] = expected[i][1];
            want[1] = expected[i][2];
        }
        for (int shift = 0; shift < 2; shift++) {
            uint8_t c = 0xFF;
            bool found =
                keyboard_layout_char(KEYBOARD_LAYOUT_UK, key, shift, &c);
            ASSERT_EQ(found, want[shift] != -1);
            if (found) ASSERT_EQ(c, want[shift]);
        }
    }

    ASSERT(keyboard_layout_is_backslash(KEYBOARD_LAYOUT_UK, 0x64));
    PASS();
}

SUITE(keyboard_layout_suite) {
    RUN_TEST(us_never_overrides);
    RUN_TEST(uk_overrides);
}
