#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "globals/feltzin_challenge_state.h"

extern void UpdateFeltzinMissionReward_us2(u8 *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern FeltzinChallengeState g_feltzin_challenge_state;
extern s32 g_feltzin_mission_index;
extern u8 *g_feltzin_enemy_table;

/* Feltzin mission three: spawns its targets on the first frame, then pays the reward when done. */
void feltzin_mission_three_update_us2(u8 *actor) {
    s32 n;
    s32 count;
    u8 **p;

    if (g_feltzin_challenge_active == 0) {
        g_feltzin_challenge_state.pending = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        p = level_get_object_list();
        count = level_get_saved_value();
        if (count > 0) {
            n = count;
            do {
                if (*(s16 *)(*p + 0xAA) == 0xF73) {
                    entry_spawn_list_objects_with_flag(*p, 1);
                    moby_scatter_group_on_radius(*p, (u8 *)g_feltzin_enemy_table + (g_feltzin_challenge_state.count << 7) + 0x30, 64.0f);
                    moby_set_group_random_push(*p, (u8 *)g_feltzin_enemy_table + (g_feltzin_challenge_state.count << 7) + 0x30, 64.0f);
                }
                n--;
                p++;
            } while (n);
        }
    }
    if (g_feltzin_challenge_state.objectives == 0 && g_feltzin_mission_index >= 6)
        UpdateFeltzinMissionReward_us2(actor, 2);
}
