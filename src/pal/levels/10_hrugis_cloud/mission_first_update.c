#include "common.h"
#include "structs/cuboid.h"
#include "moby_classes.h"
#include "pvars/hrugis_finish_mission_reward.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/math.h"
#include "game/save.h"
#include "globals/mission_state.h"

#include "structs/moby.h"
#include "structs/vector.h"

extern int g_player_view_mode_l10 __attribute__((section(".data")));
extern int g_mission_initialized __attribute__((sda));
extern void cloud_destroy_leftover_objects(void);
extern void cloud_spawn_objects(int, int);
extern int g_hud_blink_timer_first __attribute__((sda));
extern int g_hud_blink_timer_second __attribute__((sda));
extern int g_no_first_completion_flag __attribute__((sda));
extern int g_feltzin_challenge_data_l10 __attribute__((sda));
extern int g_state_frame_count __attribute__((sda));
extern Moby *g_moby_pool_start_l10;
extern void *energy_strip_create_pal(void *, void *, int, int, int, int, int, int, float, float, float, float);
extern void mission_store_completion_counts(void);
extern void *g_gate_first __attribute__((sda));
extern void *g_gate_second __attribute__((sda));

extern MissionState g_level_challenge_state_l10;
extern Cuboid *g_spheres_alt;
extern void entry_spawn_list_objects_with_flag_pal(void *, int);
extern void hrugis_set_group_states(void *);
extern void hrugis_finish_mission_reward_pal(void *, int);
extern void hrugis_reset_mission_state(void *);

/* mission_first_update_pal, the PAL copy of mission_first_update: the same C, where the first call
   also releases the g_gate_first/1404 objects, the timer restarts at 8 instead of 10, and
   moby_mark_flag_and_append_to_list(12) also runs right after that restart.
   First call: resets the g_mission_initialized block, marks every class-0xF85 moby, spawns 75
   objects and the effect box. Then, until the 0xF85 moby reports done, each timer expiry
   either closes the g_no_first_completion_flag sequence (with g_feltzin_challenge_data_l10 raised around the
   MemcardSave call, which returns an int) or restarts state 0 through hrugis_finish_mission_reward_pal. */
void mission_first_update_pal(Moby *object)
{
    char **moby_list;
    int result;
    HrugisFinishMissionRewardVars *vars = (HrugisFinishMissionRewardVars *)object->pvars;
    char *target_moby;
    int i;
    if (!g_mission_initialized) {
        union { VecQuad q; float f[4]; } av, bv;
        g_player_view_mode_l10 = 0;
        g_mission_initialized = 1;
        g_hud_blink_timer_first = 0;
        g_hud_blink_timer_second = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        moby_list = level_get_object_list();
        result = level_get_saved_value();
        for (i = 0; i < result; i++) {
            if (*(short *)(moby_list[i] + 0xAA) == 0xF85) entry_spawn_list_objects_with_flag_pal(moby_list[i], 1);
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(75,16);
        av.q = 0; bv.q = 0;
        av.f[0] = 469.63f; av.f[1] = 407.93f; av.f[2] = 502.79f;
        bv.f[0] = 476.13f; bv.f[1] = 415.41f; bv.f[2] = 502.79f;
        energy_strip_create_pal(&av,&bv,1,2000000,0x7F7F7F,0xFF1010,70,70,0.5f,0.2f,0.402f,1.12225f);
        if (g_gate_first) {
            DeleteMoby(g_gate_first);
            g_gate_first = 0;
        }
        if (g_gate_second) {
            DeleteMoby(g_gate_second);
            g_gate_second = 0;
        }
    }
    target_moby = level_find_object_by_class_id(MOBY_CLASS_HRUGIS_BOSS);
    result = target_moby ? group_count_alive(target_moby) : 0;
    if (!result) {
        entry_init_all_registered();
        if (g_no_first_completion_flag) {
            if (fast_dec_word_timer(&vars->timer_58)) {
                vars->timer_58 = 8;
                moby_mark_flag_and_append_to_list(12);
                g_feltzin_challenge_data_l10++;
                mission_store_completion_counts();
                MemcardSave(0,-1);
                g_feltzin_challenge_data_l10--;
                moby_set_flag_bit(&g_moby_pool_start_l10[*(int *)&vars->unk_2C],1);
                g_state_frame_count = 0;
                g_no_first_completion_flag = 0;
                hero_set_state_value_c(1);
                moby_mark_flag_and_append_to_list(12);
            }
        } else if (fast_dec_word_timer(&vars->timer_58)) {
            hrugis_finish_mission_reward_pal(object,0);
            g_hud_blink_timer_first = 0;
            g_hud_blink_timer_second = 0;
        }
    }
}

/* mission_second_update_pal, the PAL copy of mission_second_update: the same C, where the first call
   also releases the g_gate_first/1404 objects and FadeToBlack takes 0x19 instead of 0x1E. */
void mission_second_update_pal(u8 *moby) {
    u8 **moby_list;
    int moby_count;
    int i;
    u8 *current;
    void *target_moby;
    int targets_left;

    if (g_mission_initialized == 0) {
        g_mission_initialized = 1;
        g_level_challenge_state_l10.waiting = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        moby_list = level_get_object_list();
        moby_count = level_get_saved_value();
        for (i = 0; i < moby_count; i++) {
            current = moby_list[i];
            switch (*(short *)(current + 0xAA)) {
            case 0xCBE:
                entry_spawn_list_objects_with_flag_pal(current, 1);
                break;
            case 0xF93:
                entry_spawn_list_objects_with_flag_pal(current, 1);
                moby_scatter_group_on_radius(moby_list[i], g_spheres_alt[g_level_challenge_state_l10.idx].position, 64.0f);
                moby_set_group_random_push(moby_list[i], g_spheres_alt[g_level_challenge_state_l10.idx].position, 64.0f);
                hrugis_set_group_states(moby_list[i]);
                break;
            }
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(0x2D, 12);
        if (g_gate_first) {
            DeleteMoby(g_gate_first);
            g_gate_first = 0;
        }
        if (g_gate_second) {
            DeleteMoby(g_gate_second);
            g_gate_second = 0;
        }
    }
    target_moby = level_find_object_by_class_id(MOBY_CLASS_FLYING_ENEMY_4);
    targets_left = target_moby ? group_count_alive(target_moby) : 0;
    if (targets_left == 0) {
        hrugis_finish_mission_reward_pal(moby, 1);
    }
    if (list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_HRUGIS_BEAM)) == 0) {
        FadeToBlack(0x19);
        hero_set_state_value_c(0);
        hrugis_reset_mission_state(moby);
    }
}

/* mission_third_update_pal, the PAL copy of mission_third_update: the same C, where the first call
   also releases the g_gate_first/1404 objects. */
void mission_third_update_pal(void *object)
{
    unsigned char **entries;
    int i, count;

    if (!g_mission_initialized) {
        g_player_view_mode_l10 = 0;
        g_mission_initialized = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        entries = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (*(short *)(entries[i] + 0xAA) == 0xF8E)
                entry_spawn_list_objects_with_flag_pal(entries[i], 1);
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(0x32, 0xC);
        if (g_gate_first) {
            DeleteMoby(g_gate_first);
            g_gate_first = 0;
        }
        if (g_gate_second) {
            DeleteMoby(g_gate_second);
            g_gate_second = 0;
        }
    }
    if (!list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_MISSION_TARGET_SHIP)))
        hrugis_finish_mission_reward_pal(object, 2);
}
