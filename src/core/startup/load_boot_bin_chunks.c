#include "common.h"
#include "structs.h"

typedef void (*BinFn)(void);

struct Chunk {
    unsigned char *dst;
    int size;
    int pad8;
    BinFn id;
};

extern int *g_level_data_ptr MACRO_ADDR;

/* rac1-decomp src/core/boot.c: func_0012DA38, `ParseBin` of boot.cpp
   (config/datamine/ntsc-u-rac1-matches.tsv pairs 0x00131CB8 with rac1's
   boot 0x0012DA38). Copy each boot-binary chunk to its destination while
   the chunk ids agree and return the id (0 when the first chunk carried
   none).

   Its own unit: rac1's config/core_text.objects gives ParseBin its own
   `boot.o` next to `crt0.o`, both built with the game compiler rather
   than `ee29`, so this file keeps the default profile while the libcdvd
   neighbours in 00131780.c need `sdk`. */
/* Copies each chunk of the next boot program into memory and returns the id of the program. */
BinFn load_boot_bin_chunks(void) {
    unsigned char *cursor;
    struct Chunk *chunk;
    unsigned char *dst;
    unsigned char *src;
    BinFn id;

    id = 0;
    cursor = (unsigned char *)(g_level_data_ptr[0] + (int)g_level_data_ptr);
    while (chunk = (struct Chunk *)cursor, cursor = (unsigned char *)(chunk + 1), dst = chunk->dst, src = cursor,
           (id == 0) ? (id = chunk->id, 1) : (id == chunk->id)) {
        if (((chunk->size & 7) == 0) && (((unsigned int)cursor & 7) == 0) && (((unsigned int)dst & 7) == 0)) {
            unsigned char *out_dword = dst;
            unsigned char *in_dword = cursor;
            unsigned char *end = dst + chunk->size;
            while (out_dword != end) {
                *(long *)out_dword = *(long *)in_dword;
                out_dword += 8;
                in_dword += 8;
            }
        } else {
            unsigned char *end = dst + chunk->size;
            while (dst != end) {
                *(int *)dst = *(int *)src;
                dst += 4;
                src += 4;
            }
        }
        cursor += chunk->size;
    }
    return id;
}
