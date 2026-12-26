#include "common.h"
#include "game/gameplay.h"
#include "structs/movie.h"
#include "structs/dma_regs.h"

extern void mpeg_start_dma4(int value);

extern void mpeg_start_dma3(int value);


/* snapshots five hardware registers into a structure, spins while one register's nibble stays set, snapshots five more and returns 1 */
/* Saves the video decoder and DMA channel registers into the buffer, waiting for the decoder to finish first. */
/* rac1-decomp src/game/movie/vibuf.c: viBufStopDMA() */
int mpeg_save_ipu_dma_state(ViBuf *buf) {
    ViBuf *saved = buf;

    WaitSema(buf->sema);
    buf->is_active = 0;
    mpeg_start_dma4(DMA_CHAIN_FROM_MEMORY);
    saved->to_ipu_address = HW_REG(DMA_TO_IPU_ADDRESS);
    saved->to_ipu_tag = HW_REG(DMA_TO_IPU_TAG);
    saved->to_ipu_count = HW_REG(DMA_TO_IPU_COUNT);
    saved->to_ipu_control = HW_REG(DMA_TO_IPU_CONTROL);
    for (;;) {
        if (!(HW_REG(IPU_CONTROL) & IPU_OUTPUT_LEFT)) {
            break;
        }
    }
    mpeg_start_dma3(0);
    saved->from_ipu_address = HW_REG(DMA_FROM_IPU_ADDRESS);
    saved->from_ipu_count = HW_REG(DMA_FROM_IPU_COUNT);
    saved->from_ipu_control = HW_REG(DMA_FROM_IPU_CONTROL);
    saved->ipu_position = HW_REG(IPU_POSITION);
    saved->ipu_control = HW_REG(IPU_CONTROL);
    SignalSema(buf->sema);
    return 1;
}

extern int mpeg_vibuf_addr_to_slot(void *, int);

struct ipu_fifo {
    unsigned base;
    unsigned link;
    int units;
    int head;
    int count;
    int pad14;
    int pad18;
    unsigned madr;
    unsigned tadr;
    unsigned qwc;
    unsigned chcr;
    unsigned d3_madr;
    unsigned d3_qwc;
    unsigned d3_chcr;
    unsigned ipu_bp;
    unsigned ipu_ctrl;
    int intr;
    int saved;
};

#define TAG_REF 3
/* The tags of the ring. */
#define TAG_REF_LAST 0 /* send these rows and stop */
/* Whether slot i of a ring is one of the `len` behind `start`. */
#define VB_IN_RANGE(i, start, len, count) \
    ((((i) + (count) - (start)) % (count)) >= 0 && (((i) + (count) - (start)) % (count)) < (len))

/* restores the saved IPU and DMA channel 3/4 registers (the inverse of mpeg_save_ipu_dma_state) after rewinding
   the channel 4 address past the bytes the IPU still holds, wrapping inside the ring buffer; each of the
   two ring-index tests is written with its % twice because retail keeps one divide but a zero check
   per use */
/* Puts back the saved video decoder and DMA state after a pause. */
/* rac1-decomp src/game/movie/vibuf.c: viBufRestartDMA() */
int mpeg_restore_ipu_dma_state(ViBuf *buf) {
    ViBuf *saved = buf;
    int bit = IPU_BIT(saved->ipu_position);
    int ahead = IPU_READ_AHEAD(saved->ipu_position);
    unsigned int address = saved->to_ipu_address - (ahead << 4);
    unsigned int rows = saved->to_ipu_count + ahead;
    unsigned int control = saved->to_ipu_control | DMA_BUSY;
    unsigned int tag = saved->to_ipu_tag;

    WaitSema(buf->sema);

    if (address < buf->data) {
        int id;
        rows = (buf->data - address) >> 4;
        tag = (unsigned int)buf->tags & PHYSICAL_ADDRESS;
        address += buf->slot_count << VI_SLOT_LOG2;
        id = (saved->to_ipu_address != buf->data &&
              saved->to_ipu_address != buf->data + (buf->slot_count << VI_SLOT_LOG2))
                 ? TAG_REF
                 : TAG_REF_LAST;
        control = (saved->to_ipu_control & PHYSICAL_ADDRESS) | (id << 28) | DMA_BUSY;
        if (!VB_IN_RANGE(0, buf->first_slot, buf->used_slots, buf->slot_count)) {
            buf->first_slot = buf->slot_count - 1;
            buf->used_slots++;
        }
    } else {
        int old_slot = mpeg_vibuf_addr_to_slot(buf, saved->to_ipu_address);
        int slot = mpeg_vibuf_addr_to_slot(buf, address);
        if (old_slot != slot) {
            int id;
            int size = buf->slot_count << VI_SLOT_LOG2;
            rows = (buf->data + (old_slot << VI_SLOT_LOG2) - address) >> 4;
            tag = ((old_slot << 4) + (unsigned int)buf->tags) & PHYSICAL_ADDRESS;
            id = (buf->data + (saved->to_ipu_address - buf->data) % size ==
                  buf->data + (((buf->first_slot + buf->used_slots) % buf->slot_count) << VI_SLOT_LOG2))
                     ? TAG_REF_LAST
                     : TAG_REF;
            control = (saved->to_ipu_control & PHYSICAL_ADDRESS) | (id << 28) | DMA_BUSY;
            if (!VB_IN_RANGE(slot, buf->first_slot, buf->used_slots, buf->slot_count)) {
                buf->first_slot = slot;
                buf->used_slots++;
            }
        }
    }

    if (saved->from_ipu_address != 0 && saved->from_ipu_count != 0) {
        HW_REG(DMA_FROM_IPU_ADDRESS) = saved->from_ipu_address;
        HW_REG(DMA_FROM_IPU_COUNT) = saved->from_ipu_count;
        mpeg_start_dma3(saved->from_ipu_control | DMA_BUSY);
    }
    if (buf->used_slots != 0) {
        /* The highest bit is set while the IPU works. A command that is only a number of bits (BCLR) empties its input
           and makes it start at that bit. */
        for (;;) {
            if ((int)HW_REG(IPU_CONTROL) >= 0) {
                break;
            }
        }
        HW_REG(IPU_COMMAND) = bit;
        for (;;) {
            if ((int)HW_REG(IPU_CONTROL) >= 0) {
                break;
            }
        }
    }
    HW_REG(DMA_TO_IPU_ADDRESS) = address;
    HW_REG(DMA_TO_IPU_TAG) = tag;
    HW_REG(DMA_TO_IPU_COUNT) = rows;
    if (buf->used_slots != 0) {
        mpeg_start_dma4(control);
    }
    HW_REG(IPU_CONTROL) = saved->ipu_control;
    buf->is_active = 1;
    SignalSema(buf->sema);
    return 1;
}

extern void DeleteSema(int value);
/* Stops DMA channel 4, clears its addresses and releases the buffer's semaphore. */
int mpeg_vibuf_stop_dma(int *vibuf)
{
    mpeg_start_dma4(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(vibuf[16]);
    return 1;
}
