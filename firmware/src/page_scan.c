#include "rtl8761bu.h"

/*
 * Hear new devices calling in.
 *
 * Linux asks the adapter to listen for paired devices for 11 ms every 1.28 s,
 * on half of the call channels at a time. Two things go wrong with that:
 *
 * With nothing connected, a controller or headset can take up to 2.56 s to get
 * through. There is no Classic traffic to protect then, so listen every 0.3 s
 * (0.6 s with a Bluetooth LE device connected) on both halves. The intervals
 * are just off round numbers so this can't stay in step with LE scanning, which
 * often repeats every 320 ms, and keep losing to it.
 *
 * With a controller streaming, a scan waits for airtime it rarely gets, so a
 * second one can't connect. Bit 7 of 0x120 puts listening ahead of connections.
 * Leaving it on costs the streaming controller some reports, so it only goes on
 * once a scan is due and off again when the radio reports that scan as
 * finished. The ROM's own due time (0x801230E4) is no use for this: its idle
 * loop restarts a scan that is due and moves that time 2.56 s ahead before the
 * scan has run.
 *
 * That isn't enough while connections are polled every 2.5 ms. A scan is added
 * up from the bits of time in between, and with polling that fast 11 ms of
 * listening took about 300 ms with an LE keyboard connected. At the normal 22.5
 * ms it takes about 27 ms. The ROM polls that fast whenever there is just one
 * connection, so that stops for as long as the scan goes first.
 *
 * It gives up after a while, in case something else keeps the radio busy.
 *
 * With two or more connections only every third scan gets this. It has to be an
 * odd number, because a caller switches halves every 1.28 s and an even one
 * would keep meeting it on the same half.
 */
#define LINK_STATE 0x801259ECu /* the offsets below are from here */
#define PAGING 0x10            /* nonzero while paging or running an inquiry */
#define SCAN_INTERVAL 0x18     /* 0.625 ms */
#define SCAN_ENABLE 0x16A
#define SCO_LINKS 0x16F
#define ESCO_LINKS 0x171
#define ACL_LINKS 0x173
#define FAST_POLLING 0x175
#define SCAN_BOTH_HALVES 0x180
#define LE_LINK_MASK (0x801239FE - 0x801259EC)
#define SCAN_DUE 0x801230E4u         /* 312.5 us clock, 28 bits */
#define SCAN_TIMER_TAKEN 0x801211E0u /* 1: ROM is using 0x30 as a timer */

#define FAST_INTERVAL 486u
#define FAST_INTERVAL_LE 972u

#define REG_030 (*(volatile uint16_t*)0xB6000030u)
#define PAGE_SCAN_DONE 0x8000u
#define REG_120 (*(volatile uint16_t*)0xB6000120u)
#define SCAN_FIRST 0x80u
#define TIME_LIMIT 320u /* 100 ms */

#define CONNECTIONS 0x8012DC50u
#define CONNECTION_SIZE 0x2B8u
#define CONNECTION_COUNT 10u
#define POLL_NOW 0x68 /* current poll interval */
#define POLL_NORMAL 0x82

static uint32_t g_fast_scan;
static uint32_t g_scan_due; /* 312.5 us clock, 28 bits */

/* 0x801211F0: the ROM is about to (re)start page scanning. 0 lets it carry on.
 */
__attribute__((noinline)) uint32_t set_page_scan(void)
{
    uint32_t irq = rom_80009104();
    volatile uint8_t* state = base_ptr(LINK_STATE);

    if (U8(base_ptr(SCAN_TIMER_TAKEN), 0) != 1u)
    {
        uint32_t interval = U16(state, SCAN_INTERVAL);
        uint32_t both = (U8(state, SCAN_BOTH_HALVES) & 1u) << 11;
        uint32_t fast = U8(state, ACL_LINKS) == 0u;
        uint32_t limit =
            U16(state, LE_LINK_MASK) != 0u ? FAST_INTERVAL_LE : FAST_INTERVAL;

        g_fast_scan = fast;
        if (fast != 0u && interval > limit)
        {
            interval = limit;
            both = 1u << 11;
        }
        (*hook_12048c)(0x30, (interval + 1u) >> 1);
        (*hook_12048c)(
            0xAA,
            (*(volatile uint16_t*)0xB60000AAu & 0xF7FFu) | both);
    }
    rom_80009120(irq);
    return 0;
}

/*
 * SCAN_FIRST: listening goes ahead of connections, and those are polled at
 * their normal rate. 0: back to how the ROM does it.
 */
static __attribute__((noinline)) void set_scan_first(uint32_t first)
{
    uint32_t irq = rom_80009104();

    if (first == 0u)
    {
        rom_800362b5(); /* fast polling on again if there is just one connection
                         */
    }
    else if (U8(base_ptr(LINK_STATE), FAST_POLLING) != 0u)
    {
        volatile uint8_t* conn = base_ptr(CONNECTIONS);

        rom_800361e5(); /* fast polling off, timers back to normal */
        /* The ROM doesn't note the new interval, and then wouldn't speed up
         * again. */
        for (uint32_t i = 0; i < CONNECTION_COUNT;
            i++, conn += entry_size(CONNECTION_SIZE))
        {
            U16(conn, POLL_NOW) = U16(conn, POLL_NORMAL);
        }
    }
    (*hook_12048c)(0x120, (REG_120 & ~SCAN_FIRST) | first);
    rom_80009120(irq);
}

/*
 * 0x801210E0: scan interrupt. Does what the ROM would do next, so the status is
 * only read once, and returns 1 to skip that. 0 leaves it to the ROM.
 */
uint32_t page_scan_done(void)
{
    if (U8(base_ptr(SCAN_TIMER_TAKEN), 0) != 0u)
    {
        return 0;
    }
    uint32_t status = REG_030;
    rom_8003894d(status);
    if ((status & PAGE_SCAN_DONE) != 0u)
    {
        g_scan_due =
            U32(base_ptr(SCAN_DUE),
                0); /* just set to this scan's start plus the interval */
        set_scan_first(0);
    }
    return 1;
}

/*
 * Called for every Classic packet, and before every LE event with only_end set.
 * Paging and voice links need the radio more. A new connection is safe without
 * a check, the next scan is seconds away.
 */
void let_page_scan_in(uint32_t only_end)
{
    volatile uint8_t* state = base_ptr(LINK_STATE);
    uint32_t links = U8(state, ACL_LINKS);

    if (links == 0u)
    {
        return;
    }
    if (g_fast_scan != 0u)
    {
        set_page_scan();
    }
    uint32_t irq = rom_80009104();
    uint32_t now = (uint32_t)(*hook_120494)();
    uint32_t interval = U16(state, SCAN_INTERVAL);
    uint32_t late = now - g_scan_due;

    if (links != 1u)
    {
        late -= interval * 4u; /* two more intervals */
    }
    late <<= 4;
    if (late < 0u - (1u << 23))
    { /* due, or further away than any interval */
        if (late >= TIME_LIMIT << 4)
        {
            g_scan_due = now + interval * 2u;
            set_scan_first(0);
        }
        else if ((only_end | U32(state, PAGING) | U8(state, SCO_LINKS) |
                     U8(state, ESCO_LINKS)) == 0u &&
            U8(state, SCAN_ENABLE) != 0u &&
            U8(base_ptr(SCAN_TIMER_TAKEN), 0) != 1u)
        {
            set_scan_first(SCAN_FIRST);
        }
    }
    rom_80009120(irq);
}
