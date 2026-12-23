#include "names.h"
/* Decode the compressed one-bit occlusion map into 0x8000 output bytes.
 * Adapted from OpenRAC/rac1-decomp src/game/menu.c:
 * decode_compressed_occlusion_map, GPL-3.0, revision
 * 8bbc6b38d1136b66391241e660043c9136ebb518.
 * The fixed scratchpad work area is 0x2400 bytes, including carry space;
 * packed 0x400-byte chunks are copied out before the expanded window advances.
 * Destination retains the retail 16-byte alignment and 0x8000-byte extent
 * contract; input streams supply valid encoded run/span commands.
 */
#include "common.h"

extern void mem_clear(void *, unsigned int, int);
extern void mem_fast_helper_c(void *, const void *, int);


/* Expands the compressed occlusion map into 0x8000 bytes at `dst`, 0x400 at a time, using
   scratchpad memory. `spans` holds pairs of bytes to skip and bytes to fill; the filled values
   alternate between 1 and 0 in runs whose lengths come from `run_lengths`. Every 8 expanded
   bytes are then packed into the bits of one output byte. */
void map_decode_compressed_occlusion(void *dst, const unsigned char *run_lengths, const unsigned char *spans) {
    unsigned char *dst_end;
    unsigned char *end;
    const unsigned char *span;
    unsigned char *cursor;
    unsigned char *next_dst;
    unsigned char *next;
    unsigned char *wrapped;
    unsigned char *expanded;
    unsigned char *packed;
    unsigned char *from;
    unsigned char *to;
    int run_left;
    int n;
    int run_value;

    dst_end = (unsigned char *)dst + 0x8000;
    end = (unsigned char *)0x70002000;
    span = spans;
    run_left = *run_lengths >> 1;
    run_lengths++;
    mem_clear((void *)0x70000000, 0, 0x2400);
    run_value = 1;
    cursor = (unsigned char *)0x70000000;
    for (;;) {
        next_dst = (unsigned char *)dst + 0x400;
        do {
            cursor += *span++;
            n = *span++;
            if (n != 0) {
                do {
                    n--;
                    next = cursor + 1;
                    if (run_left == 0) {
                        do {
                            run_left = *run_lengths++;
                            run_value = !run_value;
                        } while (run_left == 0);
                    }
                    *cursor = run_value;
                    run_left--;
                    cursor = next;
                } while (n != 0);
            }
        } while (cursor < end);
        expanded = (unsigned char *)0x70000000;
        packed = (unsigned char *)0x70000000;
        do {
            *packed = *expanded++;
            *packed |= *expanded++ << 1;
            *packed |= *expanded++ << 2;
            *packed |= *expanded++ << 3;
            *packed |= *expanded++ << 4;
            *packed |= *expanded++ << 5;
            *packed |= *expanded++ << 6;
            *packed |= *expanded++ << 7;
            packed++;
        } while (expanded < end);
        mem_fast_helper_c(dst, (void *)0x70000000, 0x400);
        dst = next_dst;
        if (next_dst == dst_end) {
            return;
        }
        mem_clear((void *)0x70000000, 0, 0x2000);
        wrapped = cursor - 0x2000;
        from = (unsigned char *)0x70002000;
        to = (unsigned char *)0x70000000;
        if (cursor > end) {
            do {
                *to++ = *from++;
            } while (from < cursor);
        }
        mem_clear((void *)0x70002000, 0, 0x400);
        cursor = wrapped;
    }
}
