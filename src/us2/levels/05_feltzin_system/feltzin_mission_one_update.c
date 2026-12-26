#include "common.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/math.h"
#include "globals/feltzin_challenge_state.h"

extern int g_feltzin_challenge_active __attribute__((sda));
extern int g_feltzin_no_challenge_flag __attribute__((sda));
extern int g_feltzin_frame_counter __attribute__((sda));
extern FeltzinChallengeState g_feltzin_challenge_state;
extern int g_feltzin_mission_index;
extern char *g_feltzin_target_mobys;
extern char g_str_feltzin_transition_src[] SDATA(D_L05_001B1380);
extern char g_str_feltzin_transition_dest[] SDATA(D_L05_001B1370);
extern void ship_point_camera_at_target(void *, void *);
extern void UpdateFeltzinMissionReward_us2(char *, int);

/* feltzin_mission_one_update_us2, the v2.00 copy of feltzin_mission_one_update: the same C, where the timer arm calls
   moby_mark_flag_and_append_to_list(6) first, not last, and no longer runs feltzin_mission_clamp_save_counts and MemcardSave under
   the g_feltzin_challenge_data count. */
void feltzin_mission_one_update_us2(Moby *actor)
{
    Vec4 a;
    Vec4 b;
    Vec4 c;
    FeltzinChallengeVars *state = actor->pvars;
    char **item;
    int count;
    int count2;

    if (g_feltzin_challenge_active == 0) {
        g_feltzin_challenge_state.pending = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        item = level_get_object_list();
        count = level_get_saved_value();
        a.q = 0;
        a.f[0] = 487.0f;
        a.f[1] = 526.0f;
        a.f[2] = 531.0f;
        if (count > 0) {
            int n = count;
            do {
                switch (*(short *)(*item + 0xAA)) {
                case 0x957:
                case 0x97C:
                case 0xF76:
                    entry_spawn_list_objects_with_flag(*item, 1);
                    moby_scatter_group_on_radius(*item, &a, 64.0f);
                    moby_set_group_random_push(*item, &a, 64.0f);
                    break;
                }
                item++;
            } while (--n != 0);
        }
    }
    if (g_feltzin_challenge_state.objectives != 0 || g_feltzin_mission_index < 6)
        return;
    if (g_feltzin_challenge_state.wave <= 0) {
        if (fast_dec_word_timer(&state->fifth) == 0)
            return;
        state->fifth = 120;
        ship_start_transition(g_str_feltzin_transition_src, g_str_feltzin_transition_dest, 200);
        a.q = 0;
        b.q = 0;
        c.q = 0;
        actor->state = 3;
        a.f[0] = 593.5f;
        a.f[1] = 599.0f;
        a.f[2] = 566.0f;
        b.f[0] = 512.5f;
        b.f[1] = 530.0f;
        b.f[2] = 540.0f;
        c.f[0] = 438.0f;
        c.f[1] = 487.0f;
        c.f[2] = 535.0f;
        ship_point_camera_at_target(&a, &c);
        item = level_get_object_list();
        count2 = level_get_saved_value();
        if (count2 > 0) {
            int n = count2;
            do {
                switch (*(short *)(*item + 0xAA)) {
                case 0x957:
                case 0x97C:
                case 0xF76:
                    entry_spawn_list_objects_with_flag(*item, 1);
                    moby_scatter_group_on_radius(*item, &a, 10.0f);
                    moby_set_group_random_push(*item, &b, 20.0f);
                    break;
                }
                item++;
            } while (--n != 0);
        }
    } else if (g_feltzin_no_challenge_flag != 0) {
        if (fast_dec_word_timer(&state->fifth) != 0) {
            state->fifth = 25;
            moby_mark_flag_and_append_to_list(6);
            moby_set_flag_bit(g_feltzin_target_mobys + (state->unk_2C << 8), 1);
            g_feltzin_frame_counter = 0;
            g_feltzin_no_challenge_flag = 0;
            hero_set_state_value_c(1);
        }
    } else if (fast_dec_word_timer(&state->fifth) != 0) {
        UpdateFeltzinMissionReward_us2(actor, 0);
    }
}
