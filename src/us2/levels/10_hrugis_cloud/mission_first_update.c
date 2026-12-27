#include "common.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/math.h"
#include "moby_classes.h"
#include "globals/mission_state.h"
/* mission_first_update_us2 and mission_second_update_us2, the v2.00 copies of mission_first_update and
 * mission_second_update: the same C, plus destroying the two path markers gate_course_update_us2 may
 * have left behind (as mission_third_update_us2 does). mission_first_update_us2 also drops the
 * g_feltzin_challenge_data_l10 / mission_store_completion_counts / MemcardSave block and calls moby_mark_flag_and_append_to_list first.
 * Their own unit for -G8. */
#include "pvars/hrugis_finish_mission_reward.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_player_view_mode_l10 __attribute__((section(".data")));
extern int g_mission_initialized __attribute__((sda));
extern void cloud_destroy_leftover_objects(void);
extern void cloud_spawn_objects(int, int);
extern int g_hud_blink_timer_first __attribute__((sda));
extern int g_hud_blink_timer_second __attribute__((sda));
extern int g_no_first_completion_flag __attribute__((sda));
extern int g_state_frame_count __attribute__((sda));
extern Moby *g_moby_pool_start_l10;
extern void *CreateEnergyStrip(void *, void *, int, int, int, int, int, int, float, float, float, float);

extern MissionState g_level_challenge_state_l10;
extern Cuboid *g_spheres_alt;
extern void hrugis_set_group_states(void *);
extern void hrugis_finish_mission_reward_us2(void *, int);
extern void hrugis_reset_mission_state(void *);
extern void *g_gate_first __attribute__((sda)), *g_gate_second __attribute__((sda));

void mission_first_update_us2(Moby *object)
{
    char **moby_list;
    int result;
    HrugisFinishMissionRewardVars *vars = object->pvars;
    char *target_moby;
    int i;
    if (!g_mission_initialized) {
        union { VecQuad q; float f[4]; } start_point, end_point;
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
            if (*(short *)(moby_list[i] + 0xAA) == 0xF85) entry_spawn_list_objects_with_flag(moby_list[i], 1);
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(75,16);
        start_point.q = 0; end_point.q = 0;
        start_point.f[0] = 469.63f; start_point.f[1] = 407.93f; start_point.f[2] = 502.79f;
        end_point.f[0] = 476.13f; end_point.f[1] = 415.41f; end_point.f[2] = 502.79f;
        CreateEnergyStrip(&start_point,&end_point,1,2000000,0x7F7F7F,0xFF1010,70,70,0.5f,0.2f,0.402f,1.12225f);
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
                vars->timer_58 = 10;
                moby_mark_flag_and_append_to_list(12);
                moby_set_flag_bit(&g_moby_pool_start_l10[vars->unk_2C],1);
                g_state_frame_count = 0;
                g_no_first_completion_flag = 0;
                hero_set_state_value_c(1);
            }
        } else if (fast_dec_word_timer(&vars->timer_58)) {
            hrugis_finish_mission_reward_us2(object,0);
            g_hud_blink_timer_first = 0;
            g_hud_blink_timer_second = 0;
        }
    }
}

void mission_second_update_us2(u8 *moby) {
    u8 **moby_list;
    int moby_count;
    int i;
    Moby *current;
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
            switch (current->oclass) {
            case MOBY_CLASS_HRUGIS_BEAM:
                entry_spawn_list_objects_with_flag(current, 1);
                break;
            case MOBY_CLASS_FLYING_ENEMY_4:
                entry_spawn_list_objects_with_flag(current, 1);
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
        hrugis_finish_mission_reward_us2(moby, 1);
    }
    if (list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_HRUGIS_BEAM)) == 0) {
        FadeToBlack(0x1E);
        hero_set_state_value_c(0);
        hrugis_reset_mission_state(moby);
    }
}
