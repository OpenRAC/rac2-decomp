#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


/* rac1-decomp src/core/0012A2F0.c: func_0012AB60 */
/* Get n bits: peek them (mpeg_peek_top_bits64), then consume them
   (sysbit_flush). */
int mpeg_get_bits_from_stream(void *stream, int bit_count) {
    int bits = mpeg_peek_top_bits64(stream, bit_count);
    sysbit_flush(stream, bit_count);
    return bits;
}
