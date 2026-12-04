// SPDX-License-Identifier: MIT

#include <hardware/clocks.h>
#include <hardware/pio.h>
#include <pico/stdlib.h>

#include "ws2812.h"
#include "ws2812.pio.h"

static PIO ws2812_pio;
static uint ws2812_sm;

void ws2812_init(unsigned int pin)
{
	pio_sm_config c;
	float div;
	uint offset;

	ws2812_pio = pio0;
	offset = pio_add_program(ws2812_pio, &ws2812_program);
	ws2812_sm = pio_claim_unused_sm(ws2812_pio, true);

	pio_gpio_init(ws2812_pio, pin);
	pio_sm_set_consecutive_pindirs(ws2812_pio, ws2812_sm, pin, 1, true);

	c = ws2812_program_get_default_config(offset);
	sm_config_set_sideset_pins(&c, pin);
	sm_config_set_out_shift(&c, false, true, 24);
	sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);

	div = (float)clock_get_hz(clk_sys) /
	      (800000.0f * (ws2812_T1 + ws2812_T2 + ws2812_T3));
	sm_config_set_clkdiv(&c, div);

	pio_sm_init(ws2812_pio, ws2812_sm, offset, &c);
	pio_sm_set_enabled(ws2812_pio, ws2812_sm, true);

	/* Start with the LED dark */
	ws2812_put_rgb(0, 0, 0);
}

void ws2812_put_rgb(uint8_t r, uint8_t g, uint8_t b)
{
	uint32_t word;

	r = ((uint32_t)r * WS2812_BRIGHTNESS) / 255;
	g = ((uint32_t)g * WS2812_BRIGHTNESS) / 255;
	b = ((uint32_t)b * WS2812_BRIGHTNESS) / 255;

#if WS2812_RGB_ORDER
	word = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
#else
	word = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
#endif

	/* 24 bit word, left aligned for the PIO's MSB-first shift */
	pio_sm_put_blocking(ws2812_pio, ws2812_sm, word << 8u);
}
