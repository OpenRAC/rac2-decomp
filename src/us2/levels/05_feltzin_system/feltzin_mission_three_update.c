#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "structs/space_mission.h"

extern void feltzin_mission_reward_update_us2(u8 *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern s32 g_level_frame_count_l05;
extern Cuboid *g_spheres_l05;

/* Feltzin mission three: spawns its targets on the first frame, then pays the reward when done. */
void feltzin_mission_three_update_us2(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **objects;

    if (g_feltzin_challenge_active == 0) {
        g_space_mission_state_l05.cease_fire = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        objects = space_get_enemy_kinds();
        count = cam_is_look_skipped();
        if (count > 0) {
            remaining = count;
            do {
                if (((Moby *)(*objects))->oclass == MOBY_CLASS_FELTZIN_ENEMY_A) {
                    space_spawn_enemy_group(*objects, 1);
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[g_space_mission_state_l05.arena_sphere].position, 64.0f);
                    moby_set_group_random_push(*objects, g_spheres_l05[g_space_mission_state_l05.arena_sphere].position, 64.0f);
                }
                remaining--;
                objects++;
            } while (remaining);
        }
    }
    if (g_space_mission_state_l05.enemies == 0 && g_level_frame_count_l05 >= 6)
        feltzin_mission_reward_update_us2(moby, 2);
}
