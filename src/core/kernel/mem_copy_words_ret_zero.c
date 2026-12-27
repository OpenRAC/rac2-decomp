#include "common.h"
#include "structs.h"

extern void GetOsdConfigParam(void *);

extern void SetOsdConfigParam(void *);

extern int boot_test_hw_bit_field(void);

/* rac1-decomp src/core/0011D0D0.c: func_0011D370 */
/*
 * A word-at-a-time copy of nbytes (rounded down to words); returns 0.
 *
 * Exact under 2.9-ee. Retail leaves the loop branch's delay slot empty,
 * and that is 2.9-ee itself: it pads the short loop with nops in its own
 * output and leaves the bnez unfilled (as in libdma's dma_memclr).
 * Under 2.95.3 reorg fills the slot with the `addiu $4,$4,4` bump, 52
 * bytes against 56, which is what kept this a stub.
 */
/* Copies a block of words from one place to another and returns zero. */
int mem_copy_words_ret_zero(int *dst, int *src, unsigned int nbytes) {
    unsigned int i;
    for (i = 0; i < nbytes >> 2; i++) {
        *dst++ = *src++;
    }
    return 0;
}

ASM_FUNC("asm/core", func_0011F8C0);

/* rac1-decomp src/core/0011DBE8.c: func_0011DC50 */
/* Reads a word through GetOsdConfigParam, rewrites its 13..15 bit field to 1,
   pushes it back, re-reads it and restores the original. Returns whether
   the field read back as 0. `srl` (not `sra`) at the end is the tell that
   the scratch word is unsigned. */
/* Tests a hardware setting by changing it, reading it back and restoring it. Returns whether the test passed. */
int boot_test_hw_bit_field(void) {
    unsigned int saved;
    unsigned int cur;
    GetOsdConfigParam(&saved);
    cur = (saved & 0xFFFF1FFF) | 0x2000;
    SetOsdConfigParam(&cur);
    GetOsdConfigParam(&cur);
    SetOsdConfigParam(&saved);
    return ((cur >> 13) & 7) == 0;
}
