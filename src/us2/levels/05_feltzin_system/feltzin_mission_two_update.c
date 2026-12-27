#include "common.h"
#include "structs/cuboid.h"
#include "moby_classes.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/text.h"
#include "structs/space_mission.h"

extern void feltzin_mission_reward_update_us2(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure_us2(u8 *a0, s32 a1);

extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_level_frame_count_l05 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern u8 g_feltzin_timer[] __attribute__((section(".sdata")));
extern Cuboid *g_spheres_l05;

/* Controls the second Feltzin mission: sets up the scene once, then starts the reward when the
   timer is done or reports a failure when the time runs out. */
void feltzin_mission_two_update_us2(Moby *moby)
{
    FeltzinChallengeVars *vars = moby->pvars;
    u8 **objects;
    u32 count;
    s32 index;
    s32 objectCount;

    fast_dec_word_timer(g_feltzin_timer);
    if (g_feltzin_challenge_active == 0) {
        g_space_mission_state_l05.cease_fire = 0;
        *(s32 *)g_feltzin_timer = 0x1C20;
        vars->delay = 0x1C20;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        objects = space_get_enemy_kinds();
        objectCount = cam_is_look_skipped();
        if (objectCount > 0) {
            count = objectCount;
            do {
                Moby *object = *objects;

                if (object->oclass == MOBY_CLASS_FELTZIN_ENEMY_C) {
                    f32 scale = 64.0f;

                    space_spawn_enemy_group(object, 1);
                    index = g_space_mission_state_l05.arena_sphere;
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[index].position, scale);
                    index = g_space_mission_state_l05.arena_sphere;
                    moby_set_group_random_push(*objects, g_spheres_l05[index].position, scale);
                }
                count--;
                objects++;
            } while (count != 0);
        }
    }
    if (g_space_mission_state_l05.enemies == 0 && g_level_frame_count_l05 >= 6) {
        feltzin_mission_reward_update_us2(moby, 1);
        return;
    }
    if (fast_dec_word_timer(&vars->delay) != 0)
        feltzin_mission_handle_failure_us2(moby, 1);
}
