#ifndef _SCREENSAVER_H_
#define _SCREENSAVER_H_

#include <stdint.h>

// style is a screensaver_style_t
void screensaver_start(uint8_t style);

// draw the next frame, call once per screen refresh
void screensaver_step(void);

#endif
