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
#include "game/save.h"
#include "game/vehicles.h"
#include "globals/feltzin_challenge_state.h"

extern int g_feltzin_challenge_active __attribute__((sda));
extern int g_feltzin_no_challenge_flag __attribute__((sda));
extern int g_feltzin_frame_counter __attribute__((sda));
extern int g_feltzin_challenge_data __attribute__((sda));
extern FeltzinChallengeState g_level_challenge_state_l05;
extern int g_level_frame_count_l05;
extern Moby *g_moby_pool_start_l05;
extern char g_str_feltzin_transition_src[] SDATA(D_L05_001B1380);
extern char g_str_feltzin_transition_dest[] SDATA(D_L05_001B1370);
extern void entry_spawn_list_objects_with_flag_pal(char *, int);
extern void ship_start_transition_pal(void *, void *, int);
extern void feltzin_mission_clamp_save_counts(void);
extern void feltzin_mission_reward_update_pal(char *, int);

/* feltzin_mission_one_update_pal, the PAL copy of feltzin_mission_one_update: the same C, where the 25 frame timer
 * becomes 21 (25 at 50 Hz) and the timer arm also calls moby_mark_flag_and_append_to_list(6). */
void feltzin_mission_one_update_pal(Moby *actor)
{
    Vec4 point;
    Vec4 second_point;
    Vec4 camera_target;
    FeltzinChallengeVars *vars = actor->pvars;
    char **objects;
    int count;
    int object_count;

    if (g_feltzin_challenge_active == 0) {
        g_level_challenge_state_l05.pending = 0;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        point.q = 0;
        point.f[0] = 487.0f;
        point.f[1] = 526.0f;
        point.f[2] = 531.0f;
        if (count > 0) {
            int remaining = count;
            do {
                switch (*(short *)(*objects + 0xAA)) {
                case 0x957:
                case 0x97C:
                case 0xF76:
                    entry_spawn_list_objects_with_flag_pal(*objects, 1);
                    moby_scatter_group_on_radius(*objects, &point, 64.0f);
                    moby_set_group_random_push(*objects, &point, 64.0f);
                    break;
                }
                objects++;
            } while (--remaining != 0);
        }
    }
    if (g_level_challenge_state_l05.objectives != 0 || g_level_frame_count_l05 < 6)
        return;
    if (g_level_challenge_state_l05.wave <= 0) {
        if (fast_dec_word_timer(&vars->fifth) == 0)
            return;
        vars->fifth = 100;
        ship_start_transition_pal(g_str_feltzin_transition_src, g_str_feltzin_transition_dest, 200);
        point.q = 0;
        second_point.q = 0;
        camera_target.q = 0;
        actor->state = 3;
        point.f[0] = 593.5f;
        point.f[1] = 599.0f;
        point.f[2] = 566.0f;
        second_point.f[0] = 512.5f;
        second_point.f[1] = 530.0f;
        second_point.f[2] = 540.0f;
        camera_target.f[0] = 438.0f;
        camera_target.f[1] = 487.0f;
        camera_target.f[2] = 535.0f;
        ship_point_camera_at_target(&point, &camera_target);
        objects = level_get_object_list();
        object_count = level_get_saved_value();
        if (object_count > 0) {
            int remaining = object_count;
            do {
                switch (*(short *)(*objects + 0xAA)) {
                case 0x957:
                case 0x97C:
                case 0xF76:
                    entry_spawn_list_objects_with_flag_pal(*objects, 1);
                    moby_scatter_group_on_radius(*objects, &point, 10.0f);
                    moby_set_group_random_push(*objects, &second_point, 20.0f);
                    break;
                }
                objects++;
            } while (--remaining != 0);
        }
    } else if (g_feltzin_no_challenge_flag != 0) {
        if (fast_dec_word_timer(&vars->fifth) != 0) {
            vars->fifth = 21;
            moby_mark_flag_and_append_to_list(6);
            g_feltzin_challenge_data++;
            feltzin_mission_clamp_save_counts();
            MemcardSave(0, -1);
            g_feltzin_challenge_data--;
            moby_set_flag_bit(&g_moby_pool_start_l05[*(int *)((char *)vars + 0x2C)], 1);
            g_feltzin_frame_counter = 0;
            g_feltzin_no_challenge_flag = 0;
            hero_set_state_value_c(1);
            moby_mark_flag_and_append_to_list(6);
        }
    } else if (fast_dec_word_timer(&vars->fifth) != 0) {
        feltzin_mission_reward_update_pal(actor, 0);
    }
}
