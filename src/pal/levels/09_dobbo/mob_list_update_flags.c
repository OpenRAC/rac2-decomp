#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/mob_list.h"

extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));
extern void update_equipment_pieces_pal(void *);
extern void gfx_draw_state_nine_pulsing_quad_pal(void *);

/* mob_list_update_flags_pal, the PAL copy of mob_list_update_flags: the same C, with a game-state
   test before the 0xFA0 mob's call and its angle 0.061086535f becoming 0.07330384f. */
void mob_list_update_flags_pal(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = g_scene_playback_state.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            update_equipment_pieces_pal(mob);
        if (mob != 0) {
            int class_id = 0xFA0;

            if (mob->oclass == class_id && g_current_map_index != 0x33 && (unsigned int)mob->pvars != 0)
                math_store_angle_update_result(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }
    if (g_current_map_index == LEVEL_DOBBO && g_scene_playback_state.mode == 1)
        gfx_add_draw_callback_first(gfx_draw_state_nine_pulsing_quad_pal, *(void **)((char *)&g_scene_playback_state + 0x194));
}
