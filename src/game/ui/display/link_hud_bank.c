#include "common.h"
#include "structs/hud.h"
/* Carried from rac3-decomp (src/frontbin/38DED0.c, func_00392FD0): the same instructions.
   Gives group N of the table at g_hud_group_size_table its size (rounded up to 16) once: the
   entries of the group in both entry lists (g_hud_palettes, g_hud_images) lose their top bit and
   move up by it. hud_unlink_bank_group undoes it. */

extern HudFileHeader *g_hud_group_size_table[];
extern HudTexture *g_hud_images[];
extern HudTexture *g_hud_palettes[];

/* Gives HUD bank `group` its size, rounded up to 16, if it has none yet: the bank's entries in
   both entry lists lose their top bit and move up by that size. */
void LinkHudBank(s32 group, s32 size) {
    s32 start;
    s32 index;
    s32 end;
    if (g_hud_group_size_table[0]->bank_address[group] == 0) {
        size = (size + 0xF) & 0xFFFFFFF0;
        g_hud_group_size_table[0]->bank_address[group] = size;
        start = (group != 0) ? g_hud_group_size_table[0]->palette_ends[group - 1] : 0;
        end = g_hud_group_size_table[0]->palette_ends[group];
        for (index = start; index < end; index++) {
            g_hud_palettes[0][index].data &= ~HUD_NOT_LOADED;
            g_hud_palettes[0][index].data += size;
        }
        start = (group != 0) ? g_hud_group_size_table[0]->image_ends[group - 1] : 0;
        end = g_hud_group_size_table[0]->image_ends[group];
        for (index = start; index < end; index++) {
            g_hud_images[0][index].data &= ~HUD_NOT_LOADED;
            g_hud_images[0][index].data += size;
        }
    }
}
