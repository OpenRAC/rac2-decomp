#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


/* rac1-decomp src/core/0012A2F0.c: func_0012ABB0 */
/* Get one bit, as mpeg_get_bits_from_stream. */
int mpeg_get_bit_from_stream(void *stream) {
    int bit;
    bit = r1_func_0012AAA8(stream, 1);
    r1_func_0012AAC8(stream, 1);
    return bit;
}
