#include "common.h"
#include "structs/mpeg.h"
#include "structs/dma_regs.h"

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


/* Gives the movie decoder the address and size of its output buffer. */
/* rac1-decomp src/core/mpeg/demux.c: sce_mpeg_get_picture() */
int mpeg_set_output_buffer(struct sceMpeg *mpeg, unsigned int addr, int max_blocks) {
    struct MpegDecoder *decoder = mpeg->sys;

    decoder->csc_output = 1;
    decoder->out_addr = (addr & PHYSICAL_ADDRESS) | UNCACHED_SEGMENT;
    decoder->out_max_size = max_blocks;
    decoder->out_max_height = 0;
    decoder->out_max_width = 0;
    return r1_func_0012BDD0(mpeg);
}

/* Reads the value that a resource points to. */
unsigned int mpeg_read_indirect_word(IndirectWord *resource)
{
    return *resource->value;
}
