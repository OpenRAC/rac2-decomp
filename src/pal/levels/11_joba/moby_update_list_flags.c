#include "common.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"


extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));
extern void ship_update_parts_pal(void *);
extern void level_start_progress_cue(void *);

/* moby_update_list_flags_pal, the PAL copy of moby_update_list_flags: the same C, where the 0xFA0 mob's call
   is skipped in game state 0x33 and its float argument 0.061086535f becomes 0.07330384f (6/5 for 50 Hz).
   Walks the level's list of mobs; when the game state is 0xB and the list's word at +0x30 is 2 it
   queues level_start_progress_cue. */
void moby_update_list_flags_pal(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = g_scene_playback_state.mobs[i];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts_pal(mob);
        if (mob != 0) {
            int kind = 0xFA0;

            if (mob->oclass == kind && g_current_map_index != 0x33 && (unsigned int)mob->pvars != 0)
                moby_pulse_glow(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }
    if (g_current_map_index == LEVEL_JOBA && g_scene_playback_state.mode == 2)
        gfx_add_draw_callback_first(level_start_progress_cue, 0);
}
