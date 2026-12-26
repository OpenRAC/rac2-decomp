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
extern int g_feltzin_challenge_data __attribute__((sda));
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
extern void feltzin_mission_clamp_save_counts(void);
extern int MemcardSave(int, int);
extern void moby_set_flag_bit(char *, int);
extern void hero_set_state_value_c(int);
extern void moby_mark_flag_and_append_to_list(int);
extern void UpdateFeltzinMissionReward(char *, int);

/* Controls the first Feltzin mission: on the first frame it sets up the scene and points the
   nearby objects at a target, later it moves the camera and hands over to the reward code. */
void feltzin_mission_one_update(Moby *actor)
{
    Vector point;
    Vector second_point;
    Vector camera_target;
    MissionOneVars *vars = actor->pvars;
    char **objects;
    int count;
    int object_count;

    if (g_feltzin_challenge_active == 0) {
        g_feltzin_challenge_state[11] = 0;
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
                case 0x957 /* moby class 2391 */:
                case 0x97C /* moby class 2428 */:
                case 0xF76 /* moby class 3958 */:
                    entry_spawn_list_objects_with_flag(*objects, 1);
                    moby_scatter_group_on_radius(*objects, &point, 64.0f);
                    moby_set_group_random_push(*objects, &point, 64.0f);
                    break;
                }
                objects++;
            } while (--remaining != 0);
        }
    }
    if (g_feltzin_challenge_state[4] != 0 || g_feltzin_mission_index < 6)
        return;
    if (g_feltzin_challenge_state[5] <= 0) {
        if (fast_dec_word_timer(&vars->timer) == 0)
            return;
        vars->timer = 120;
        ship_start_transition(g_str_feltzin_transition_src, g_str_feltzin_transition_dest, 200);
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
                case 0x957 /* moby class 2391 */:
                case 0x97C /* moby class 2428 */:
                case 0xF76 /* moby class 3958 */:
                    entry_spawn_list_objects_with_flag(*objects, 1);
                    moby_scatter_group_on_radius(*objects, &point, 10.0f);
                    moby_set_group_random_push(*objects, &second_point, 20.0f);
                    break;
                }
                objects++;
            } while (--remaining != 0);
        }
    } else if (g_feltzin_no_challenge_flag != 0) {
        if (fast_dec_word_timer((char *)vars + 0x58) != 0) {
            *(int *)((char *)vars + 0x58) = 25;
            g_feltzin_challenge_data++;
            feltzin_mission_clamp_save_counts();
            MemcardSave(0, -1);
            g_feltzin_challenge_data--;
            moby_set_flag_bit(g_feltzin_target_mobys + (*(int *)((char *)vars + 0x2C) << 8), 1);
            g_feltzin_frame_counter = 0;
            g_feltzin_no_challenge_flag = 0;
            hero_set_state_value_c(1);
            moby_mark_flag_and_append_to_list(6);
        }
    } else if (fast_dec_word_timer((char *)vars + 0x58) != 0) {
        UpdateFeltzinMissionReward(actor, 0);
    }
}
