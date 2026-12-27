#include "common.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "structs/space_mission.h"
/* gorn_stage_materials_apply_us2, the v2.00 copy of ApplyGornStageMaterials: the same C, and on the first pass it also deletes g_gate_first_l15 and g_gate_second_l15 when their field 0x34 is set. */

extern void gorn_finish_challenge_stage(u8 *a0, s32 a1);

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern u8 *g_gate_first_l15 __attribute__((sda));
extern u8 *g_gate_second_l15 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l15;
extern s32 g_level_frame_count_l15;
extern Cuboid *g_spheres_l15;

/* Applies both material passes to matching objects once, then advances the stage. */
void gorn_stage_materials_apply_us2(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **objects;

    if (g_mission_initialized_l15 == 0) {
        g_space_mission_state_l15.cease_fire = 0;
        g_mission_initialized_l15 = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        objects = space_get_enemy_kinds();
        count = cam_is_look_skipped();
        if (count > 0) {
            remaining = count;
            do {
                if (((Moby *)(*objects))->oclass == MOBY_CLASS_FLYING_ENEMY_4) {
                    space_spawn_enemy_group(*objects, 1);
                    moby_scatter_group_on_radius(*objects, g_spheres_l15[g_space_mission_state_l15.arena_sphere].position, 64.0f);
                    moby_set_group_random_push(*objects, g_spheres_l15[g_space_mission_state_l15.arena_sphere].position, 64.0f);
                }
                remaining--;
                objects++;
            } while (remaining);
        }
        if (g_gate_first_l15 != 0 && *(unsigned short *)(g_gate_first_l15 + 0x34) != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0 && *(unsigned short *)(g_gate_second_l15 + 0x34) != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (g_space_mission_state_l15.enemies == 0 && g_level_frame_count_l15 >= 6)
        gorn_finish_challenge_stage(moby, 1);
}
