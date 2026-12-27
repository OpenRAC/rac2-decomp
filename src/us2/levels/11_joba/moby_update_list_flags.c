#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"

extern MobList g_scene_playback_state;

/* sda in this -G0 unit gives the bare-symbol load, as in level_process_mob_list_us2. */
extern int g_current_map_index __attribute__((sda));

extern void UpdateEquipmentPieces_us2(void *);

extern void level_start_progress_cue(void *);

/* moby_update_list_flags_us2, the USA v2.00 copy of moby_update_list_flags: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33, UpdateEquipmentPieces becomes UpdateEquipmentPieces_us2, and the mob pointer is read as
   base + i * 4 + 0x18C rather than g_scene_playback_state.mobs[i], as in level_process_mob_list_us2. */
void moby_update_list_flags_us2(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_scene_playback_state + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == 0xE29 /* moby class 3625 */)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54 /* moby class 3412 */)
            UpdateEquipmentPieces_us2(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)mob->pvars != 0)
            math_store_angle_update_result(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_JOBA && g_scene_playback_state.mode == 2)
        gfx_add_draw_callback_first(level_start_progress_cue, 0);
}
