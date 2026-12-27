#include "common.h"
#include "structs/moby.h"
#include "units.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    u32 p68;
    u8 pad6C[0xAA - 0x6C];
    s16 type;
} L02_Mob;


extern MobList g_scene_playback_state_l02;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` in the loop and after
   it and, as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas
   makes of it there. */
extern int g_current_map_index __attribute__((sda));


extern void UpdateEquipmentPieces_us2(void *);


extern void cutscene_draw_intro_overlays(void *);

/* level_update_moby_list_effects_us2, the USA v2.00 copy of level_update_moby_list_effects: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33, UpdateEquipmentPieces becomes UpdateEquipmentPieces_us2, and the mob pointer is read as
   base + i * 4 + 0x18C rather than g_scene_playback_state_l02.mobs[i], as in level_process_mob_list_us2. */
void level_update_moby_list_effects_us2(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l02.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_scene_playback_state_l02 + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54)
            UpdateEquipmentPieces_us2(mob);
        if (mob != 0 && mob->oclass == 0xFA0 && g_current_map_index != 0x33 && mob->pvars != 0)
            math_store_angle_update_result(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_scene_playback_state_l02.mode == 2)
        gfx_add_draw_callback_first(cutscene_draw_intro_overlays, 0);
}
