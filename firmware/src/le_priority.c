#include "rtl8761bu.h"

/*
 * Give Classic devices the airtime of LE devices that are asleep.
 *
 * An LE keyboard may agree to skip some connection events when it has nothing
 * to say (30 of every 31 on mine), but the adapter still reserves and calls on
 * every one. With two controllers connected that cost them about 70 reports a
 * second.
 *
 * So use the lowest priority for events the device is allowed to sleep through,
 * so Classic traffic wins if both want the radio. Everything is normal again
 * when the device has to listen, for a while after it sends something, while
 * there is something to send to it, and during LE scanning or advertising.
 */
#define RAM 0x80120000u        /* the offsets below are from here */
#define PRIORITY 0x0066u       /* what the ROM goes back to */
#define NORMAL 0x0152u         /* top 3 bits */
#define ROM_IS_USING_1 0x1048u /* ROM lowered it for a Classic link */
#define ROM_IS_USING_7 0x133Au /* ROM raised it for a new LE link */
#define SCAN_1 0x3854u
#define SCAN_2 0x3870u
#define SCAN_3 0x50D0u
#define IN_FLIGHT 0x54FFu /* 8 bytes per link */
#define ACL_LINKS 0x5B5Fu

#define ASLEEP 1u
#define CENTRAL_LINKS 8u
#define STAY_AWAKE 128u /* events, so 1.9 s at 15 ms */

static struct
{
    uint8_t last_reply,
        awake; /* low byte of the event, events left to stay awake */
} g_links[CENTRAL_LINKS];

/* Called right before each event of an LE link, and with NO_LINK when one
 * closes. */
void set_le_priority(uint32_t index, volatile uint8_t* link)
{
    volatile uint8_t* ram = base_ptr(RAM);
    uint32_t priority = U8(ram, NORMAL) >> 5;

    if (index < CENTRAL_LINKS)
    {
        uint32_t latency = U16(link, 0x26); /* events it may skip */
        uint32_t event = U16(link, 0x28);
        uint32_t reply = U16(link, 0x48); /* event of its last reply */
        uint32_t early = (reply - g_links[index].last_reply - 2u) & 0xFFu;
        uint32_t awake = g_links[index].awake;

        g_links[index].last_reply = (uint8_t)reply;
        /*
         * A reply well before it had to means it has something to say. Replies
         * in back-to-back events don't count, they can be left over from a
         * wake-up.
         */
        if ((int32_t)early < (int32_t)latency - 6)
        {
            awake = STAY_AWAKE;
        }
        else if (awake != 0u)
        {
            awake--;
        }
        g_links[index].awake = (uint8_t)awake;
        awake |= (U8(ram, SCAN_1) | U8(ram, SCAN_2) | U8(ram, SCAN_3)) & 1u;
        awake |= U8(link, 0x130) | U8(link, 0x13C) | U8(link, 0x142) |
            U8(ram + index * 8u, IN_FLIGHT);
        awake |= U8(ram, ACL_LINKS) == 0u;
        awake |= (int32_t)((event - reply) & 0xFFFFu) >=
            (int32_t)latency - 1; /* it has to listen */
        if (awake == 0u)
        {
            priority = ASLEEP;
        }
    }
    if (U8(ram, PRIORITY) != priority)
    {
        U8(ram, PRIORITY) = (uint8_t)priority;
        if ((U16(ram, ROM_IS_USING_1) | U8(ram, ROM_IS_USING_7)) == 0u)
        {
            (*hook_120894)(priority);
        }
    }
}
