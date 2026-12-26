#include "common.h"
#include "game/render.h"

extern void tex_load_pack_to_vram_us2(int);
extern u8 *g_object_l03_pointer_table[];
extern unsigned char *g_level_pack_data;
extern int g_iop_block_table[] __attribute__((sda));

/* tex_load_level_pack_pal, the PAL copy of tex_load_level_pack: the same C, where tex_load_pack_to_vram
   becomes tex_load_pack_to_vram_pal and 0x001A7290 becomes 0x001A7310. */
void tex_load_level_pack_us2(void *param)
{
    tex_load_pack_to_vram_us2(param);
    tex_build_draw_packets(param);
    load_copy_header_relocate_pointers((u8 *)g_object_l03_pointer_table[0], g_level_pack_data);
    g_iop_block_table[0] = (int)param;
}


typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));
