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
#include "globals/feltzin_challenge_state.h"

extern void UpdateFeltzinMissionReward_us2(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure_us2(u8 *a0, s32 a1);

extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_level_frame_count_l05 __attribute__((sda));
extern FeltzinChallengeState g_level_challenge_state_l05;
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
        g_level_challenge_state_l05.pending = 0;
        *(s32 *)g_feltzin_timer = 0x1C20;
        vars->delay = 0x1C20;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        objectCount = level_get_saved_value();
        if (objectCount > 0) {
            count = objectCount;
            do {
                Moby *object = *objects;

                if (object->oclass == MOBY_CLASS_FELTZIN_ENEMY_C) {
                    f32 scale = 64.0f;

                    entry_spawn_list_objects_with_flag(object, 1);
                    index = g_level_challenge_state_l05.count;
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[index].position, scale);
                    index = g_level_challenge_state_l05.count;
                    moby_set_group_random_push(*objects, g_spheres_l05[index].position, scale);
                }
                count--;
                objects++;
            } while (count != 0);
        }
    }
    if (g_level_challenge_state_l05.objectives == 0 && g_level_frame_count_l05 >= 6) {
        UpdateFeltzinMissionReward_us2(moby, 1);
        return;
    }
    if (fast_dec_word_timer(&vars->delay) != 0)
        feltzin_mission_handle_failure_us2(moby, 1);
}
