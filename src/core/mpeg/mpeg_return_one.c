#include "common.h"
#include "structs/mpeg.h"

typedef struct IndirectWord
{
    unsigned char reserved[64];
    unsigned int *value;
} IndirectWord;

/* Returns the constant integer 1. Matches mpeg_return_one disassembly and decompilation. */
int mpeg_return_one(void) {
    return 1;
}

extern int r1_func_0012BDD0(void *);


/* rac1-decomp src/core/0012AC80.c: func_0012F948 */
/* Gives the movie decoder the address and size of its output buffer. */
int mpeg_set_output_buffer(sceMpeg *mpeg, unsigned int addr, int size) {
    MpegDecoder *decoder = mpeg->sys;

    decoder->csc_output = 1;
    decoder->out_addr = (addr & 0x0FFFFFFF) | 0x20000000;
    decoder->out_max_size = size;
    decoder->out_max_height = 0;
    decoder->out_max_width = 0;
    return r1_func_0012BDD0(mpeg);
}

/* Reads the value that a resource points to. */
unsigned int mpeg_read_indirect_word(IndirectWord *resource)
{
    return *resource->value;
}
