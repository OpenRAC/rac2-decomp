#include "common.h"
#include "structs/draw.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"
#include "globals/hero_moby_default.h"
/* Carried from rac3-decomp (src/boot_elf/text/398A48.c, func_00398F98): the same
   instructions with rac2's offsets. Selects entry N of the table in g_disc_table: records N
   at +0x18 of g_hero_moby_default, calls VU1_syncChain(1), hands the entry's offset (plus the base
   at +0x3E24) and size to load_read_disc_with_pause_pal for the handle in g_disc_table_handles, writes the three
   64-bit words of g_tex_draw_packets (the GS values at +0x38 of g_hero_moby_default, then two constants)
   and passes them on with tex_relocate_block. */

typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1c[0x1C];
    unsigned long f38;
} SelectState;

extern HeroMobyDefault g_hero_moby_default;
extern DiscTable g_disc_table;
extern s32 g_disc_table_handles[];
extern unsigned long g_tex_draw_packets[3];
extern s32 g_tex_block_reloc_state __attribute__((sda));
extern void tex_relocate_block(s32, s32, void *, s32);

/* Reads entry n of the disc table into memory and sends it for drawing. */
void load_disc_table_entry_for_draw_pal(s32 n) {
    s32 handle;
    g_hero_moby_default.format = n;
    VU1_syncChain(CHAIN_END);
    handle = g_disc_table_handles[0];
    load_read_disc_with_pause_pal(handle, g_disc_table.hud_looks[n].sector + g_disc_table.scene_base, g_disc_table.hud_looks[n].size);
    g_tex_draw_packets[0] = ((SelectState *)&g_hero_moby_default)->f38;
    g_tex_draw_packets[1] = 0xFFA0000000E0;
    g_tex_draw_packets[2] = 0x40000400004000;
    tex_relocate_block(handle, 0, &g_tex_block_reloc_state, -1);
}
