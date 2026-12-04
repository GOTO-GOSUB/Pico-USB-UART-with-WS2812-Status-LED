/* SPDX-License-Identifier: MIT */
#ifndef WS2812_H
#define WS2812_H

#include <stdint.h>

/* Overall LED brightness, 0-255 (WS2812s are painfully bright at 255) */
#ifndef WS2812_BRIGHTNESS
#define WS2812_BRIGHTNESS 32
#endif

/* Set to 1 if your LED uses RGB order instead of the usual GRB */
#ifndef WS2812_RGB_ORDER
#define WS2812_RGB_ORDER 0
#endif

void ws2812_init(unsigned int pin);
void ws2812_put_rgb(uint8_t r, uint8_t g, uint8_t b);

#endif /* WS2812_H */
