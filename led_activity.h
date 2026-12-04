/* SPDX-License-Identifier: MIT */
/*
 * Activity "flash" timing for the status LED. Deliberately free of any
 * Pico SDK dependency so it can be unit-tested on a host.
 *
 * Each channel (TX, RX) watches a free-running byte counter. When the counter
 * changes, the channel lights for LED_ON_US, then is forced dark for
 * LED_OFF_US so that continuous traffic shows as distinct flashes rather
 * than a solid colour, and a single byte is still visible.
 */
#ifndef LED_ACTIVITY_H
#define LED_ACTIVITY_H

#include <stdbool.h>
#include <stdint.h>

#define LED_ON_US 40000u
#define LED_OFF_US 40000u

typedef struct {
	uint32_t seen;		/* counter value at last flash */
	uint32_t on_until;
	uint32_t blank_until;
	bool on;
	bool blanking;
} led_chan_t;

/* Wrap-safe "now has reached deadline" for 32-bit microsecond timestamps */
static inline bool led_reached(uint32_t now, uint32_t deadline)
{
	return (int32_t)(now - deadline) >= 0;
}

static inline void led_chan_reset(led_chan_t *c, uint32_t count)
{
	c->seen = count;
	c->on = false;
	c->blanking = false;
}

/* Returns true while the channel's LED should be lit */
static inline bool led_chan_tick(led_chan_t *c, uint32_t now, uint32_t count)
{
	if (c->on) {
		if (led_reached(now, c->on_until)) {
			c->on = false;
			c->blanking = true;
			c->blank_until = now + LED_OFF_US;
		}
	} else if (c->blanking && led_reached(now, c->blank_until)) {
		c->blanking = false;
	}

	if (!c->on && !c->blanking && count != c->seen) {
		c->on = true;
		c->seen = count;
		c->on_until = now + LED_ON_US;
	}

	return c->on;
}

#endif /* LED_ACTIVITY_H */
