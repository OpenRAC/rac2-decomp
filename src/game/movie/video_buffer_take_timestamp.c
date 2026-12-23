#include "ps2_hw.h"
#include "names.h"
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


extern int WaitSema(int);
extern void SignalSema(int);
static inline int ts_dist(int a, int size) {
    return a % size;
}

/* Looks up the queued timestamp covering the data the decoder is reading now, returns it (both
   fields -1 if none) and marks the entry used. Always returns 1. */
int VideoBufferTakeTimestamp(VideoBuffer *video_buffer, Timestamp *timestamp) {
    unsigned int madr = D4_MADR;
    unsigned int ipu_bp = IPU_BP;
    int bit_position = *(unsigned int *)((char *)video_buffer + 0x38) & 0x7F;
    int buffer_size = video_buffer->count << 11;
    int found = 0;
    int read_offset;
    int queued_count;
    int queue_end;
    int i;

    madr -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    WaitSema(video_buffer->sema);
    timestamp->pts = -1;
    timestamp->dts = -1;
    madr += bit_position >> 3;
    madr += buffer_size;
    read_offset = (madr - video_buffer->base) % buffer_size;
    queued_count = video_buffer->f58;
    queue_end = video_buffer->f5C;
    for (i = 0; i < queued_count && !found; i++) {
        int index = (queue_end - queued_count + video_buffer->ntbl + i) % video_buffer->ntbl;
        if (ts_dist(read_offset + buffer_size - ((Timestamp *)video_buffer->tbl)[index].pos, buffer_size) < ((Timestamp *)video_buffer->tbl)[index].len) {
            found = 1;
            timestamp->pts = ((Timestamp *)video_buffer->tbl)[index].pts;
            timestamp->dts = ((Timestamp *)video_buffer->tbl)[index].dts;
            ((Timestamp *)video_buffer->tbl)[index].pts = -1;
            ((Timestamp *)video_buffer->tbl)[index].dts = -1;
            video_buffer->f58 -= (video_buffer->f58 < 2) ? video_buffer->f58 : 1;
        }
    }
    SignalSema(video_buffer->sema);
    return 1;
}
