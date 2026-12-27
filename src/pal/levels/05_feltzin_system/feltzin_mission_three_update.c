#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "structs/space_mission.h"

extern void space_spawn_enemy_group_pal(u8 *a0, s32 a1);
extern void feltzin_mission_reward_update_pal(u8 *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern s32 g_level_frame_count_l05;
extern Cuboid *g_spheres_l05;

/* Third Feltzin mission: on the first frame starts the challenge and spawns the listed objects, then pays the reward once the mission is complete. */
void feltzin_mission_three_update_pal(u8 *moby) {
    s32 remaining;
    s32 object_count;
    u8 **objects;

    if (g_feltzin_challenge_active == 0) {
        g_space_mission_state_l05.cease_fire = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        objects = space_get_enemy_kinds();
        object_count = level_get_saved_value();
        if (object_count > 0) {
            remaining = object_count;
            do {
                if (((Moby *)(*objects))->oclass == MOBY_CLASS_FELTZIN_ENEMY_A) {
                    space_spawn_enemy_group_pal(*objects, 1);
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[g_space_mission_state_l05.arena_sphere].position, 64.0f);
                    moby_set_group_random_push(*objects, g_spheres_l05[g_space_mission_state_l05.arena_sphere].position, 64.0f);
                }
                remaining--;
                objects++;
            } while (remaining);
        }
    }
    if (g_space_mission_state_l05.enemies == 0 && g_level_frame_count_l05 >= 6)
        feltzin_mission_reward_update_pal(moby, 2);
}
