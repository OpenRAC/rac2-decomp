#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"



extern MobList g_scene_playback_state_l02;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` after the loop and,
   as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas makes of
   it there. */
extern int g_current_map_index __attribute__((sda));


extern void cutscene_draw_intro_overlays_pal(void *);

/* level_update_moby_list_effects_pal, the PAL copy of level_update_moby_list_effects: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33 and its float argument scales by 6/5. The mob pointer is read as
   base + i * 4 + 0x18C rather than g_scene_playback_state_l02.mobs[i]: without a separate base + 0x18C in the
   loop, loop.c's first pass still hoists 0xFA0 (ahead of the pointer's giv) and leaves 0x33 to the
   second pass, the order retail has. */
void level_update_moby_list_effects_pal(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l02.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_scene_playback_state_l02 + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && mob->pvars != 0)
            moby_pulse_glow(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
    }
    if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_scene_playback_state_l02.mode == 2)
        gfx_add_draw_callback_first(cutscene_draw_intro_overlays_pal, 0);
}
