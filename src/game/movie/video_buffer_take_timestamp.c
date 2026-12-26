#include "common.h"
#include "game/gameplay.h"
#include "structs/movie.h"
/* Kept separate so existing wrappers retain external call bindings. */
typedef struct Timestamp {
    long pts;
    long dts;
    int pos;
    int len;
} Timestamp;

typedef struct VideoBuffer {
    unsigned int base;      /* 0x0 */
    unsigned char *tags;    /* 0x4 */
    int count;              /* 0x8 */
    int fC;                 /* 0xC */
    int f10;                /* 0x10 */
    int f14;                /* 0x14 */
    int f18;
    char pad1C[0x24];
    int sema;               /* 0x40 */
    int f44;                /* 0x44 */
    char pad48[8];
    char *tbl;              /* 0x50, entries of 0x18 bytes */
    int ntbl;               /* 0x54 */
    int f58;                /* 0x58 */
    int f5C;                /* 0x5C */
} VideoBuffer;


static inline int ts_dist(int a, int size) {
    return a % size;
}

/* The registers of the EE that the C code uses itself. */
#define HW_REG(address) (*(volatile unsigned int *)(address))
#define DMA_TO_IPU_ADDRESS 0x1000B410
#define IPU_POSITION 0x10002020 /* bits 0 to 6: the bit it reads; 8 to 11 and 16 to 17: rows in its input */
/* IPU_POSITION: the bit in the 16 bytes that the IPU reads, and how many times 16 bytes it has read ahead. */
#define IPU_BIT(position) ((position) & 127)
#define IPU_READ_AHEAD(position) ((((position) >> 16) & 3) + (((position) >> 8) & 15))

/* Looks up the queued timestamp covering the data the decoder is reading now, returns it (both
   fields -1 if none) and marks the entry used. Always returns 1. */
/* rac1-decomp src/game/movie/vibuf.c: viBufGetTs() */
int VideoBufferTakeTimestamp(ViBuf *buf, TimeStamp *stamp) {
    unsigned int address = HW_REG(DMA_TO_IPU_ADDRESS);
    unsigned int position = HW_REG(IPU_POSITION);
    int bit = IPU_BIT(buf->ipu_position);
    int size = buf->slot_count << VI_SLOT_LOG2;
    int found = 0;
    int pos;
    int used;
    int next;
    int i;

    address -= IPU_READ_AHEAD(position) << 4;
    WaitSema(buf->sema);
    stamp->pts = -1;
    stamp->dts = -1;
    address += bit >> 3;
    address += size;
    pos = (address - buf->data) % size;
    used = buf->used_stamps;
    next = buf->next_stamp;
    for (i = 0; i < used && !found; i++) {
        int number = (next - used + buf->stamp_count + i) % buf->stamp_count;
        if (ts_dist(pos + size - buf->stamps[number].pos, size) < buf->stamps[number].len) {
            found = 1;
            stamp->pts = buf->stamps[number].pts;
            stamp->dts = buf->stamps[number].dts;
            buf->stamps[number].pts = -1;
            buf->stamps[number].dts = -1;
            buf->used_stamps -= (buf->used_stamps < 2) ? buf->used_stamps : 1;
        }
    }
    SignalSema(buf->sema);
    return 1;
}
