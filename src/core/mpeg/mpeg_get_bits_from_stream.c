#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


/* rac1-decomp src/core/0012A2F0.c: func_0012AB60 */
/* Get n bits: peek them (r1_func_0012AAA8), then consume them
   (r1_func_0012AAC8). */
int mpeg_get_bits_from_stream(void *stream, int bit_count) {
    int bits = r1_func_0012AAA8(stream, bit_count);
    r1_func_0012AAC8(stream, bit_count);
    return bits;
}
