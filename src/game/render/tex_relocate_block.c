#include "common.h"
/* Relocate a packed asset block and optionally compact its packet headers. */
typedef unsigned char U8;
typedef unsigned int Q128 __attribute__((mode(TI)));
extern void STUB_printf(const char *, ...);
extern void mem_fast_helper_c(void *destination, void *source, int bytes);
extern void tex_draw_batches(void *entries, void *textures, U8 *map, int count);
extern const char g_str_tex_block_compact[];
extern U8 g_tex_block_slot_lookup[];
extern int g_tex_block_slot_sizes[];
extern Q128 g_tex_block_saved_maps[];

/* Turns the offsets inside a loaded asset block into addresses: the entry table and its data,
   the optional sub-blocks and the parts listed from +0x48, remapping texture selector bytes
   through `map`. When the byte at +0xB is set, it first compacts the data of some entries. With
   a non-negative `index` it also keeps a copy of the first 16 bytes of `map`, then draws the
   block's texture batches. */
void tex_relocate_block(U8 *block, void *textures, U8 *map, int index)
{
    int compressed = block[0xB] != 0;
    int count;
    if (compressed) {
        int size;
        STUB_printf(g_str_tex_block_compact, index);
        size = *(int *)(block + 0x2C);
        if (size > 0x3FC00) size = 0x3FC00;
        block[0xB] = 0;
        block[0x2C] = 0;
        *(short *)(block + 0x2E) = 0;
        block[0x2D] = size >> 10;
        g_tex_block_slot_sizes[g_tex_block_slot_lookup[index]] = size;
    }
    count = block[4] + block[5] + block[6];
    if (block[0x2C]) { U8 *extra_group = block + block[0x2C] * 16; count += extra_group[1]; }
    if (*(int *)block) {
        int i;
        U8 *entry;
        *(U8 **)block = block + *(int *)block;
        i = 0;
        entry = *(U8 **)block;
        for (; i < count; ++i, entry += 16) {
            U8 *data = (U8 *)(*(int *)(entry + 8) + (int)block);
            int first_two, all_three;
            *(U8 **)(entry + 8) = data;
            *(int *)entry += (int)block;
            first_two = block[4] + block[5];
            all_three = first_two + block[6];
            if (compressed && (i < first_two || i >= all_three)) {
                int j;
                for (j = 0; j < 8; j++)
                    ((unsigned short *)data)[j] = ((unsigned short *)data)[j * 2];
                *(unsigned short *)(data + 0xE) = 0;
                *(unsigned short *)(data + 0xC) = *(unsigned short *)(data + 0x18) - 16;
                mem_fast_helper_c((unsigned short *)data + j, data + 32, (entry[0xC] - 2) * 16);
            }
        }
    }
    if (*(int *)(block + 0x10)) *(U8 **)(block + 0x10) = block + *(int *)(block + 0x10);
    if (*(int *)(block + 0x14)) *(U8 **)(block + 0x14) = block + *(int *)(block + 0x14);
    if (*(int *)(block + 0x18)) *(U8 **)(block + 0x18) = block + *(int *)(block + 0x18);
    if (*(int *)(block + 0x1C)) {
        int n, i;
        *(U8 **)(block + 0x1C) = block + *(int *)(block + 0x1C);
        n = **(int **)(block + 0x1C);
        for (i = 0; i < n; ++i)
            (*(int **)(block + 0x1C))[i + 1] += (int)block;
    }
    if (*(int *)(block + 0x20)) {
        U8 *entry;
        *(U8 **)(block + 0x20) = block + *(int *)(block + 0x20);
        entry = *(U8 **)(block + 0x20);
        do {
            U8 *cursor = entry;
            *(int *)(entry + 0xC) += (int)block;
            if (*cursor != 255) {
                do {
                    *cursor = map[*cursor];
                    ++cursor;
                } while (*cursor != 255);
            }
            if (*(int *)(entry + 0xC) < 0) break;
            entry += 16;
        } while (1);
    }
    if (*(int *)(block + 0x28)) *(U8 **)(block + 0x28) = block + *(int *)(block + 0x28);
    {
    int i = 0;
    if (block[0xC]) {
        int *parts = (int *)(block + 0x48);
        do {
            int *slot = parts + i;
            if (*slot) {
                U8 *part = block + *slot;
                int j;
                int *extra_group;
                *(U8 **)slot = part;
                if (*(int *)(part + 0x14)) *(U8 **)(part + 0x14) = part + *(int *)(part + 0x14);
                for (j = 0; j < part[0x10]; ++j) {
                    int *offset_slot = (int *)(part + 0x1C) + j;
                    *offset_slot = (int)block + *offset_slot;
                }
            }
            i++;
        } while (i < block[0xC]);
    }
    }
    if (index >= 0) qcopy(&g_tex_block_saved_maps[g_tex_block_slot_lookup[index]], map);
    if (*(void **)block)
        tex_draw_batches(*(void **)block, textures, map, count);
}
