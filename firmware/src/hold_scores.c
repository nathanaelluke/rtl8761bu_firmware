#include "rtl8761bu.h"

/*
 * DualSense two-controller Bluetooth scheduling fix.
 *
 * The RTL8761BU ROM tracks a 1-byte activity score per connection starting at
 * 0x80120FA8 (12 slots; 0 means idle). Each packet adds 2 without saturation,
 * so after 128 packets the byte wraps to 0 and the scheduler starves the
 * controller for ~25 ms when another active device is sharing the radio.
 *
 * Holding high scores at 0x80 prevents rollover while 2+ connections are
 * active. When fewer than 2 connections are active, stock behavior is kept so
 * the adapter continues listening for additional controllers to join.
 */
#define ACTIVITY_SCORES_ADDR 0x80120FA8u
#define ACTIVITY_SLOTS 12u
#define ACTIVITY_HIGH 0xF0u
#define ACTIVITY_HOLD 0x80u

void hold_activity_scores(void)
{
    volatile uint8_t* scores = (volatile uint8_t*)ACTIVITY_SCORES_ADDR;
    uint32_t active = 0;

    for (uint32_t i = 0; i < ACTIVITY_SLOTS; i++)
    {
        if (scores[i] != 0u)
        {
            active++;
        }
    }
    if (active < 2u)
    {
        return;
    }
    for (uint32_t i = 0; i < ACTIVITY_SLOTS; i++)
    {
        if (scores[i] >= ACTIVITY_HIGH)
        {
            scores[i] = ACTIVITY_HOLD;
        }
    }
}
