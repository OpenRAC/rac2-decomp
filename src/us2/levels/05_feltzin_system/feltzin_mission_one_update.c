#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionOneVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x28];
    /* 0x58 */ s32 timer;
} MissionOneVars;

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } Vector;

extern int g_feltzin_challenge_active __attribute__((sda));
extern int g_feltzin_no_challenge_flag __attribute__((sda));
extern int g_feltzin_frame_counter __attribute__((sda));
extern int g_feltzin_challenge_state[];
extern int g_feltzin_mission_index;
extern char *g_feltzin_target_mobys;
extern char g_str_feltzin_transition_src[] SDATA(D_L05_001B1380);
extern char g_str_feltzin_transition_dest[] SDATA(D_L05_001B1370);
extern void music_Unpause(void);
extern void entry_init_all_registered(void);
extern void hero_set_state_value_a(int);
extern char **level_get_object_list(void);
extern int level_get_saved_value(void);
extern void entry_spawn_list_objects_with_flag(char *, int);
extern void moby_scatter_group_on_radius(char *, void *, float);
extern void moby_set_group_random_push(char *, void *, float);
extern int fast_dec_word_timer(void *);
extern void ship_start_transition(void *, void *, int);
extern void ship_point_camera_at_target(void *, void *);
extern void moby_set_flag_bit(char *, int);
extern void hero_set_state_value_c(int);
extern void moby_mark_flag_and_append_to_list(int);
extern void UpdateFeltzinMissionReward_us2(char *, int);

/* func_US2_L05_00422838, the v2.00 copy of func_L05_00420A88: the same C, where the timer arm calls
   func_002AD7B8(6) first, not last, and no longer runs func_L05_004222D8 and func_0029B3E0 under
   the D_L05_001B1350 count. */
void feltzin_mission_one_update_us2(Moby *actor)
{
    Vector a;
    Vector b;
    Vector c;
    MissionOneVars *state = actor->pvars;
    char **item;
    int count;
    int count2;

    if (g_feltzin_challenge_active == 0) {
        g_feltzin_challenge_state[11] = 0;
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
    if (g_feltzin_challenge_state[4] != 0 || g_feltzin_mission_index < 6)
        return;
    if (g_feltzin_challenge_state[5] <= 0) {
        if (fast_dec_word_timer(&state->timer) == 0)
            return;
        state->timer = 120;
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
        if (fast_dec_word_timer((char *)state + 0x58) != 0) {
            state->timer = 25;
            moby_mark_flag_and_append_to_list(6);
            moby_set_flag_bit(g_feltzin_target_mobys + (state->unk_2C << 8), 1);
            g_feltzin_frame_counter = 0;
            g_feltzin_no_challenge_flag = 0;
            hero_set_state_value_c(1);
        }
    } else if (fast_dec_word_timer((char *)state + 0x58) != 0) {
        UpdateFeltzinMissionReward_us2(actor, 0);
    }
}
