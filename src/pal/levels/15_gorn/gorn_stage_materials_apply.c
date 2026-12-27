#include "common.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "structs/space_mission.h"
/* gorn_stage_materials_apply_pal, the PAL copy of ApplyGornStageMaterials: the same C, which also deletes the two tracked mobys. */

extern void space_spawn_enemy_group_pal(u8 *a0, s32 a1);
extern void gorn_finish_challenge_stage_pal(u8 *a0, s32 a1);

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern char *g_gate_first_l15 __attribute__((sda));
extern char *g_gate_second_l15 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l15;
extern s32 g_level_frame_count_l15;
extern Cuboid *g_spheres_l15;

/* Applies both material passes to matching objects once, then advances the stage. */
void gorn_stage_materials_apply_pal(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **list;

    if (g_mission_initialized_l15 == 0) {
        g_space_mission_state_l15.cease_fire = 0;
        g_mission_initialized_l15 = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        list = space_get_enemy_kinds();
        count = cam_is_look_skipped();
        if (count > 0) {
            remaining = count;
            do {
                if (((Moby *)(*list))->oclass == MOBY_CLASS_FLYING_ENEMY_4) {
                    space_spawn_enemy_group_pal(*list, 1);
                    moby_scatter_group_on_radius(*list, g_spheres_l15[g_space_mission_state_l15.arena_sphere].position, 64.0f);
                    moby_set_group_random_push(*list, g_spheres_l15[g_space_mission_state_l15.arena_sphere].position, 64.0f);
                }
                remaining--;
                list++;
            } while (remaining);
        }
        if (g_gate_first_l15 != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (g_space_mission_state_l15.enemies == 0 && g_level_frame_count_l15 >= 6)
        gorn_finish_challenge_stage_pal(moby, 1);
}
