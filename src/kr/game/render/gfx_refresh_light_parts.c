#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"
#include "structs/draw.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/loader_archives.h"
#include "structs/disc_table.h"
#include "globals/hero_moby_default.h"
#include "structs/gs_packet.h"
#include "structs/texture_record.h"

extern int *g_level_data_ptr __attribute__((section(".sdata")));

extern void tex_load_pack_to_vram_kr(int);
extern void tex_build_draw_packets(void *);
extern u8 *g_moby_classes_l03[];
extern void load_copy_header_relocate_pointers(u8 *, u8 *);
extern unsigned char *g_level_pack_data;

/* Loads the texture pack of a level and its draw packets, then remembers the level number. */
void tex_load_level_pack_kr(void *level)
{
    tex_load_pack_to_vram_kr(level);
    tex_build_draw_packets(level);
    load_copy_header_relocate_pointers(g_moby_classes_l03[0], g_level_pack_data);
    *(int *)0x001A7290 = (int)level;
}
