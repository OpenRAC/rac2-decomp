#include "common.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/text.h"
#include "globals/gorn_challenge_vars.h"

extern void gorn_finish_challenge_stage(u8 *a0, s32 a1);

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern GornChallengeVars g_level_challenge_state_l15;
extern s32 g_level_frame_count_l15;
extern Cuboid *g_spheres_l15;

/* Applies both material passes to matching objects once, then advances the stage. */
void ApplyGornStageMaterials(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **listPtr;

    if (g_mission_initialized_l15 == 0) {
        g_level_challenge_state_l15.timer = 0;
        g_mission_initialized_l15 = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        listPtr = level_get_object_list();
        count = level_get_saved_value();
        if (count > 0) {
            remaining = count;
            do {
                if (*(s16 *)(*listPtr + 0xAA) == 0xF93 /* moby class 3987 */) {
                    entry_spawn_list_objects_with_flag(*listPtr, 1);
                    moby_scatter_group_on_radius(*listPtr, g_spheres_l15[g_level_challenge_state_l15.initial].position, 64.0f);
                    moby_set_group_random_push(*listPtr, g_spheres_l15[g_level_challenge_state_l15.initial].position, 64.0f);
                }
                remaining--;
                listPtr++;
            } while (remaining);
        }
    }
    if (g_level_challenge_state_l15.active == 0 && g_level_frame_count_l15 >= 6)
        gorn_finish_challenge_stage(moby, 1);
}
