#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern long r1_func_0012AAC8();

extern long r1_func_0012AAC8(void *, int);

/* The bitstream reader's state (func_0012E890 sets it up). */

/* rac1-decomp src/core/0012A2F0.c: func_0012ABF8 */
/* _sysbitJump (libmpeg bit.c): skip n bytes, then refill through
   _sysbitFlush. Clearing acc and bits before the total update is the
   one statement order that matches. */
/* Skips forward in the bit stream by a number of bytes and refills it. */
void mpeg_skip_bit_stream_bytes(void *stream, int byte_count) {
    BitStream *bs = stream;
    bs->acc = 0;
    bs->bits = 0;
    *(long *)&bs->total += byte_count * 8;
    bs->cur = bs->start0 + ((long)bs->total >> 3);
    if (bs->cur >= bs->end) bs->cur -= bs->len;
    r1_func_0012AAC8(bs, 0);
}
