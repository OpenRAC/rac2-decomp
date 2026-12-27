#include "common.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/text.h"
#include "globals/feltzin_challenge_state.h"

extern void UpdateFeltzinMissionReward(u8 *a0, s32 a1);

extern s32 g_feltzin_challenge_active __attribute__((sda));
extern FeltzinChallengeState g_level_challenge_state_l05;
extern s32 g_level_frame_count_l05;
extern Cuboid *g_spheres_l05;

/* Controls the third Feltzin mission: sets up the scene once, then starts the reward. */
void feltzin_mission_three_update(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **objects;

    if (g_feltzin_challenge_active == 0) {
        g_level_challenge_state_l05.pending = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        if (count > 0) {
            remaining = count;
            do {
                if (*(s16 *)(*objects + 0xAA) == 0xF73 /* moby class 3955 */) {
                    entry_spawn_list_objects_with_flag(*objects, 1);
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[g_level_challenge_state_l05.count].position, 64.0f);
                    moby_set_group_random_push(*objects, g_spheres_l05[g_level_challenge_state_l05.count].position, 64.0f);
                }
                remaining--;
                objects++;
            } while (remaining);
        }
    }
    if (g_level_challenge_state_l05.objectives == 0 && g_level_frame_count_l05 >= 6)
        UpdateFeltzinMissionReward(moby, 2);
}
