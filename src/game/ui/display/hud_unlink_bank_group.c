#include "common.h"
#include "structs/hud.h"
/* Carried from rac3-decomp (src/levels/shared/L01_0041C4A0.c, func_L01_0041C4A0): the
   same instructions. Undoes LinkHudBank for group N: its entries in both lists move
   down by the group's size and get their top bit back, and the size is cleared. Group 0
   also clears the halfword at +4 of every entry of the second list. */


extern HudFileHeader *g_hud_group_size_table[];
extern HudTexture *g_hud_images[];
extern HudTexture *g_hud_palettes[];

/* Undoes LinkHudBank for `group`: its entries in both lists move down by the bank's size and get
   their top bit back, and the size is cleared. For group 0 it also clears the halfword at +4 of
   each of that group's entries in g_hud_images. */
void hud_unlink_bank_group(int group) {
    int group_size = g_hud_group_size_table[0]->bank_address[group];
    int i;
    int end;
    int start;
    int entry;

    if (group == 0) {
        for (entry = 0; entry < g_hud_group_size_table[0]->image_ends[0]; entry++) {
            g_hud_images[0][entry].gs_block = 0;
        }
    }
    start = group != 0 ? g_hud_group_size_table[0]->palette_ends[group - 1] : 0;
    end = g_hud_group_size_table[0]->palette_ends[group];
    for (i = start; i < end; i++) {
        g_hud_palettes[0][i].data -= group_size;
        g_hud_palettes[0][i].data |= HUD_NOT_LOADED;
    }
    start = group != 0 ? g_hud_group_size_table[0]->image_ends[group - 1] : 0;
    end = g_hud_group_size_table[0]->image_ends[group];
    for (i = start; i < end; i++) {
        g_hud_images[0][i].data -= group_size;
        g_hud_images[0][i].data |= HUD_NOT_LOADED;
    }
    g_hud_group_size_table[0]->bank_address[group] = 0;
}
