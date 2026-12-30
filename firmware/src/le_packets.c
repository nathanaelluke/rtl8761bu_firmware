#include "rtl8761bu.h"

/*
 * Full-size Bluetooth LE packets.
 *
 * The ROM has eight 251-byte buffers for LE data from the computer, but the
 * stock patch told the computer they only hold 27 bytes. The radio's transmit
 * queue is filled once per connection event, so that capped uploads at
 * 8 x 27 = 216 bytes per event.
 *
 * With 27-byte packets the ROM never has to split one across radio packets.
 * With bigger ones it does, and it has a bug there: if it runs out of its ten
 * queue slots halfway through a packet, the packet is both in the queue and at
 * the head of the waiting list. When the packet size changes, 0x8004B6EC moves
 * the queue back onto the waiting list and links that packet to itself. When
 * the connection closes, the packet's buffer can be freed twice.
 *
 * So before either of those, take the packet off the waiting list.
 */
#define LE_LINKS 0x80123A20u
#define LE_LINK_SIZE 0x1ACu
#define QUEUE_SLOTS                                                            \
    0x80123600u /* 12 bytes each: pieces at +4, piece count at +9 */
#define NO_SLOT 10u

/* offsets in a link */
#define WAITING 0x128u /* first packet, last packet, count */
#define LAST_SLOT 0x141u
/* offsets in a packet */
#define LENGTH 0x002u
#define NEXT 0x100u
#define SPLIT_AT 0x106u

static volatile uint8_t* unlist_split_packet(uint32_t index, uint32_t closing)
{
    volatile uint8_t* link =
        base_ptr(LE_LINKS + (index & 0xFFu) * entry_size(LE_LINK_SIZE));
    uint32_t irq = rom_80009104();

    /* Closing, or the packet size changed (+0x10F) and transmit isn't paused.
     */
    if (closing || (U8(link, 0x10F) != 0u && (U8(link, 4) & 0x40u) == 0u))
    {
        uint32_t last = U8(link, LAST_SLOT);
        uint32_t packet = U32(link, WAITING);

        if (last < NO_SLOT)
        {
            volatile uint8_t* slot = base_ptr(QUEUE_SLOTS + last * 12u);
            volatile uint8_t* pieces = (volatile uint8_t*)U32(slot, 4);
            uint32_t count = U8(slot, 9) & 0x7Fu;

            if (U32(pieces + count * 8u, -8) == packet)
            {
                volatile uint8_t* p = base_ptr(packet);
                uint32_t next = U32(p, NEXT);

                U32(link, WAITING) = next;
                if (next == 0u)
                {
                    U32(link, WAITING + 4u) = 0;
                }
                U8(link, WAITING + 8u)--;
                if (closing)
                {
                    /* No more gets queued, so it is done once these pieces are.
                     */
                    U16(p, LENGTH) = U16(p, SPLIT_AT);
                }
            }
        }
    }
    rom_80009120(irq);
    return link;
}

/* 0x801208EC: right before the ROM fills the transmit queue for an event. */
void le_before_transmit(uint32_t index)
{
    rom_8005bea9(index);
    let_page_scan_in(1);
    set_le_priority(index, unlist_split_packet(index, 0));
}

/* 0x80125120: a connection is closing. 0 lets the ROM carry on. */
uint32_t le_before_close(uint32_t index)
{
    set_le_priority(NO_LINK, unlist_split_packet(index, 1));
    return 0;
}
