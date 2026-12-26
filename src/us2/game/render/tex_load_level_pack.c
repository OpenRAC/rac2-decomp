#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
extern void tex_load_pack_to_vram_us2(int);
extern void tex_build_draw_packets(void *);
extern u8 *g_object_l03_pointer_table[];
extern void load_copy_header_relocate_pointers(u8 *, u8 *);
extern unsigned char *g_level_pack_data;
extern int g_iop_block_table[] __attribute__((sda));

/* func_PAL_00292CD0, the PAL copy of func_002923C0: the same C, where func_00292078
   becomes func_PAL_00292988 and 0x001A7290 becomes 0x001A7310. */
void tex_load_level_pack_us2(void *param)
{
    tex_load_pack_to_vram_us2(param);
    tex_build_draw_packets(param);
    load_copy_header_relocate_pointers((u8 *)g_object_l03_pointer_table[0], g_level_pack_data);
    g_iop_block_table[0] = (int)param;
}


typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));

