#include "common.h"
#include "structs/movie.h"
#include "structs/dma_regs.h"

extern int DIntr(void);
extern int SignalSema(int);
extern int WaitSema(int);

extern s32 sceCdRead(s32, s32, u8 *, u8 *);

extern s32 sceCdSyncS(s32);


extern void EIntr(void);

extern void F0b028b34_FUN_00350878(char *a, unsigned int b, int c, int d);

extern void F0b028b34_FUN_00350808(int a);

/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */


/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */


/* Reads disc sectors into a buffer and moves the read position forward when it succeeds. */
s32 mpeg_read_disc_sectors(u8 *reader, u8 *dest, s32 byteCount, s32 failFlag) {
    u8 readMode[3];
    s32 sectors = byteCount >> 11;
    s32 result = 0;
    readMode[0] = 100; readMode[1] = 1; readMode[2] = 0;
    sceCdRead(*(s32 *)(reader+4), sectors, dest, readMode);
    if (failFlag == 0) {
        *(s32 *)(reader+4) += sectors;
        sceCdSyncS(0);
        result = byteCount;
    }
    return result;
}

/* An address without its bits for the cache, as the DMA wants it. */
#define PHYSICAL_ADDRESS 0x0FFFFFFF

/* Turns a memory address inside the video buffer into a slot number. */
/* rac1-decomp src/game/movie/vibuf.c: getFIFOindex() */
int mpeg_vibuf_addr_to_slot(ViBuf *buf, unsigned int address) {
    unsigned int mask = PHYSICAL_ADDRESS;
    if (address == (((buf->slot_count << 4) + (unsigned int)buf->tags + 16) & mask)) {
        return 0;
    }
    return (address - buf->data) >> VI_SLOT_LOG2;
}

/* The registers of the EE that the C code uses itself. */
#define DMA_HOLD_WRITE 0x1000F590
#define DMA_HOLD_READ 0x1000F520
#define DMA_HOLD_ALL 0x10000
/* DMA channels 3 (from the IPU) and 4 (to the IPU). */
#define DMA_FROM_IPU_CONTROL 0x1000B000

/* Starts DMA channel 3 with the given control value. */
/* rac1-decomp src/game/movie/vibuf.c: setD3_CHCR() */
void mpeg_start_dma3(unsigned int control) {
    DIntr();
    *(volatile unsigned int *)DMA_HOLD_WRITE = *(volatile unsigned int *)DMA_HOLD_READ | DMA_HOLD_ALL;
    *(volatile unsigned int *)DMA_FROM_IPU_CONTROL = control;
    *(volatile unsigned int *)DMA_HOLD_WRITE = *(volatile unsigned int *)DMA_HOLD_READ & ~DMA_HOLD_ALL;
    EIntr();
}

#define DMA_TO_IPU_CONTROL 0x1000B400

/* Starts DMA channel 4 with the given control value. */
/* rac1-decomp src/game/movie/vibuf.c: setD4_CHCR() */
void mpeg_start_dma4(unsigned int control) {
    DIntr();
    *(volatile unsigned int *)DMA_HOLD_WRITE = *(volatile unsigned int *)DMA_HOLD_READ | DMA_HOLD_ALL;
    *(volatile unsigned int *)DMA_TO_IPU_CONTROL = control;
    *(volatile unsigned int *)DMA_HOLD_WRITE = *(volatile unsigned int *)DMA_HOLD_READ & ~DMA_HOLD_ALL;
    EIntr();
}

/* Builds a DMA tag from an address, flags and size. */
/* rac1-decomp src/game/movie/vibuf.c: scTag2() */
void scTag2(unsigned long *tag, unsigned int address, unsigned int id, unsigned int rows) {
    *tag = ((unsigned long)address << 32) | ((unsigned long)id << 28) | (unsigned long)rows;
}

extern int CreateSema(int *);

/* What create_semaphore takes. The code here sets max_count and init_count, and some of it option, always to 0. */
typedef struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

/* Sets up the video input buffer and then resets it. */
/* rac1-decomp src/game/movie/vibuf.c: viBufCreate() */
int mpeg_vibuf_init(ViBuf *buf, int data, unsigned int tags, int slot_count, TimeStamp *stamps, int stamp_count) {
    SemaParam sema;

    buf->data = data;
    buf->tags = (unsigned char *)UNCACHED(tags);
    buf->slot_count = slot_count;
    buf->size = slot_count << VI_SLOT_LOG2;
    buf->stamps = stamps;
    buf->stamp_count = stamp_count;
    sema.init_count = 1;
    sema.max_count = 1;
    buf->sema = CreateSema(&sema);
    mpeg_vibuf_reset(buf);
    buf->total_bytes = 0;
    return 1;
}

#define TAG_REF 3
#define SLOT_ROWS (VI_SLOT_SIZE / 16)
#define TAG_NEXT 2

/* Clears the video input buffer, builds its DMA tag chain and starts DMA channel 4. */
/* rac1-decomp src/game/movie/vibuf.c: viBufReset() */
int mpeg_vibuf_reset(ViBuf *buf) {
    int i;

    buf->is_active = 1;
    buf->first_slot = 0;
    buf->used_slots = 0;
    buf->new_bytes = 0;
    buf->used_stamps = 0;
    buf->next_stamp = 0;

    for (i = 0; i < buf->stamp_count; i++) {
        buf->stamps[i].pts = -1;
        buf->stamps[i].dts = -1;
        buf->stamps[i].pos = 0;
        buf->stamps[i].len = 0;
    }

    for (i = 0; i < buf->slot_count; i++) {
        unsigned int mask = PHYSICAL_ADDRESS;
        F0b028b34_FUN_00350878((unsigned long *)(buf->tags + i * 16), ((i << VI_SLOT_LOG2) + buf->data) & mask, TAG_REF, SLOT_ROWS);
    }
    {
        unsigned int mask = PHYSICAL_ADDRESS;
        F0b028b34_FUN_00350878((unsigned long *)(buf->tags + i * 16), (unsigned int)buf->tags & mask, TAG_NEXT, 0);

        *(volatile unsigned int *)DMA_TO_IPU_COUNT = 0;
        *(volatile unsigned int *)DMA_TO_IPU_ADDRESS = buf->data & mask;
        *(volatile unsigned int *)DMA_TO_IPU_TAG = (unsigned int)buf->tags & mask;
    }
    F0b028b34_FUN_00350808(DMA_CHAIN_FROM_MEMORY);
    return 1;
}

/* Works out the free space in the video buffer as one or two memory ranges. */
/* rac1-decomp src/game/movie/vibuf.c: viBufBeginPut() */
void mpeg_vibuf_get_free_regions(ViBuf *buf, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    int used;
    int put;
    int free;

    WaitSema(buf->sema);

    used = buf->used_slots + 2;
    put = ((buf->first_slot + buf->used_slots) << VI_SLOT_LOG2) + buf->new_bytes;
    free = ((buf->slot_count - used) << VI_SLOT_LOG2) - buf->new_bytes;
    put = put % buf->size;

    if (buf->size - put >= free) {
        *first = (unsigned char *)(buf->data + put);
        *first_size = free;
        *second = 0;
        *second_size = 0;
    } else {
        *first = (unsigned char *)(buf->data + put);
        *first_size = buf->size - put;
        *second = (unsigned char *)buf->data;
        *second_size = free - (buf->size - put);
    }

    SignalSema(buf->sema);
}
