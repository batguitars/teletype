#include "screensaver.h"

#include <string.h>

// this
#include "device_config.h"

// libavr32
#include "font.h"
#include "init_teletype.h"
#include "random.h"
#include "region.h"
#include "screen.h"

// Interrupts are paused while sending data to the screen, so to avoid affecting
// the timing of triggers no frame draws more than a single line of the screen.

#define WIDTH 128
#define HEIGHT 64
#define BAND_HEIGHT 8

#define TEXT "TELETYPE"
#define TEXT_LEVEL 6
#define TEXT_FRAMES 3  // frames per movement
// The box drawn has a margin at least as big as each movement, that way drawing
// it in the new position also clears the text from the old one.
#define TEXT_STEP_X 2  // must be even
#define TEXT_STEP_Y 1
#define TEXT_BOX_H (FONT_CHARH + 2 * TEXT_STEP_Y)

#define STAR_COUNT 24
#define STARS_PER_FRAME 4

static const uint8_t star_levels[] = { 1, 3, 6, 10, 15, 10, 6, 3, 1, 0 };
#define STAR_PHASES (sizeof(star_levels))

typedef struct {
    uint8_t x, y, phase;
} star_t;

// screen_draw_region uses 1 byte per pixel
static uint8_t pixels[WIDTH * BAND_HEIGHT];

static uint8_t style;
static uint8_t band;  // next band to clear, animation starts after the last one
static uint8_t frame;
static random_state_t rng;

static uint8_t text_x, text_y, text_w;
static int8_t text_dx, text_dy;

static star_t stars[STAR_COUNT];
static uint8_t next_star;

static void move_star(star_t* star) {
    star->x = random_next(&rng) % WIDTH;
    star->y = random_next(&rng) % HEIGHT;
}

void screensaver_start(uint8_t new_style) {
    style = new_style;
    band = 0;
    frame = 0;
    random_seed(&rng, get_ticks());

    // width needs to be even, font_string_region_clip needs space on the right
    text_w = (font_string_pixels(TEXT) + 2 * TEXT_STEP_X + 7) & ~1;
    text_x = (random_next(&rng) % (WIDTH - text_w)) & ~1;
    text_y = random_next(&rng) % (HEIGHT - TEXT_BOX_H);
    text_dx = TEXT_STEP_X;
    text_dy = TEXT_STEP_Y;

    next_star = 0;
    for (uint8_t i = 0; i < STAR_COUNT; i++) {
        move_star(&stars[i]);
        stars[i].phase = random_next(&rng) % STAR_PHASES;
    }
}

static void step_text(void) {
    if (++frame < TEXT_FRAMES) return;
    frame = 0;

    if (text_x + text_dx < 0 || text_x + text_dx > WIDTH - text_w)
        text_dx = -text_dx;
    if (text_y + text_dy < 0 || text_y + text_dy > HEIGHT - TEXT_BOX_H)
        text_dy = -text_dy;
    text_x += text_dx;
    text_y += text_dy;

    region box = { .w = text_w,
                   .h = TEXT_BOX_H,
                   .len = text_w * TEXT_BOX_H,
                   .x = text_x,
                   .y = text_y,
                   .data = pixels };
    memset(pixels, 0, box.len);
    font_string_region_clip(&box, TEXT, TEXT_STEP_X, TEXT_STEP_Y, TEXT_LEVEL,
                            0);
    screen_draw_region(box.x, box.y, box.w, box.h, box.data);
}

static void step_stars(void) {
    for (uint8_t i = 0; i < STARS_PER_FRAME; i++) {
        star_t* star = &stars[next_star];
        if (++next_star >= STAR_COUNT) next_star = 0;

        // the last phase is black, so it's safe to move after drawing it
        uint8_t pair[2] = { 0, 0 };
        pair[star->x & 1] = star_levels[star->phase];
        screen_draw_region(star->x & ~1, star->y, 2, 1, pair);

        if (++star->phase >= STAR_PHASES) {
            star->phase = 0;
            move_star(star);
        }
    }
}

void screensaver_step() {
    if (band < HEIGHT / BAND_HEIGHT) {
        memset(pixels, 0, sizeof(pixels));
        screen_draw_region(0, band * BAND_HEIGHT, WIDTH, BAND_HEIGHT, pixels);
        band++;
        return;
    }

    switch (style) {
        case SCREENSAVER_TEXT: step_text(); break;
        case SCREENSAVER_STARS: step_stars(); break;
        default: break;
    }
}
