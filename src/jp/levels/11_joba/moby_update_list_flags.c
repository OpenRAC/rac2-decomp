#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"

extern MobList g_scene_playback_state;

extern int g_current_map_index __attribute__((sda));

extern void ship_update_parts_jp(void *);

extern void level_start_progress_cue(void *);

/* The Japanese copy of moby_update_list_flags. */
void moby_update_list_flags_jp(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_scene_playback_state + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts_jp(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)mob->pvars != 0)
            moby_pulse_glow(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_JOBA && g_scene_playback_state.mode == 2)
        gfx_add_draw_callback_first(level_start_progress_cue, 0);
}
