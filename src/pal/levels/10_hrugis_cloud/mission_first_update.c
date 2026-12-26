#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionFirstVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x28];
    /* 0x58 */ s32 timer;
} MissionFirstVars;

extern int g_mission_progress_flag __attribute__((section(".data")));
extern int g_mission_initialized __attribute__((sda));
extern void music_Unpause(void);
extern void entry_init_all_registered(void);
extern void hero_set_state_value_a(int);
extern void *level_get_object_list(void);
extern int level_get_saved_value(void);
extern void cloud_destroy_leftover_objects(void);
extern void cloud_spawn_objects(int, int);
extern void hero_set_state_value_c(int);
extern int g_hud_blink_timer_first __attribute__((sda));
extern int g_hud_blink_timer_second __attribute__((sda));
extern int g_no_first_completion_flag __attribute__((sda));
extern int g_mission_completion_counts __attribute__((sda));
extern int g_state_frame_count __attribute__((sda));
extern char *g_moby_base_table;
extern void *energy_strip_create_pal(void *, void *, int, int, int, int, int, int, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern void mission_store_completion_counts(void);
extern int MemcardSave(int, int);
extern void moby_set_flag_bit(void *, int);
extern void moby_mark_flag_and_append_to_list(int);
extern void DeleteMoby(void *);
extern void *g_gate_first __attribute__((sda));
extern void *g_gate_second __attribute__((sda));

typedef struct { int idx; u8 pad[0x28]; int f2C; } G221CD0;
extern G221CD0 g_mission_state;
extern u8 *g_spot_record_table;
extern void entry_spawn_list_objects_with_flag_pal(void *, int);
extern void moby_scatter_group_on_radius(void *, void *, f32);
extern void moby_set_group_random_push(void *, void *, f32);
extern void hrugis_set_group_states(void *);
extern void *level_find_object_by_class_id(int);
extern int group_count_alive(void *);
extern void hrugis_finish_mission_reward_pal(void *, int);
extern int list_count_ready_objects(void *);
extern void FadeToBlack(int);
extern void hrugis_reset_mission_state(void *);

/* func_PAL_L10_00429880, the PAL copy of func_L10_00424028: the same C, where the first call
   also releases the D_L10_001B1400/1404 objects, the timer restarts at 8 instead of 10, and
   func_002AD7B8(12) also runs right after that restart.
   First call: resets the D_L10_001B13A4 block, marks every class-0xF85 moby, spawns 75
   objects and the effect box. Then, until the 0xF85 moby reports done, each timer expiry
   either closes the D_L10_001B1444 sequence (with D_L10_001B1390 raised around the
   func_0029B3E0 call, which returns an int) or restarts state 0 through func_PAL_L10_00429620. */
void mission_first_update_pal(Moby *object)
{
    char **all;
    int result;
    MissionFirstVars *st = object->pvars;
    char *p;
    int i;
    if (!g_mission_initialized) {
        typedef int Quad __attribute__((mode(TI)));
        union { Quad q; float f[4]; } av, bv;
        g_mission_progress_flag = 0;
        g_mission_initialized = 1;
        g_hud_blink_timer_first = 0;
        g_hud_blink_timer_second = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        all = level_get_object_list();
        result = level_get_saved_value();
        for (i = 0; i < result; i++) {
            if (*(short *)(all[i] + 0xAA) == 0xF85) entry_spawn_list_objects_with_flag_pal(all[i], 1);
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
    p = level_find_object_by_class_id(0xF85);
    result = p ? group_count_alive(p) : 0;
    if (!result) {
        entry_init_all_registered();
        if (g_no_first_completion_flag) {
            if (fast_dec_word_timer(&st->timer)) {
                st->timer = 8;
                moby_mark_flag_and_append_to_list(12);
                g_mission_completion_counts++;
                mission_store_completion_counts();
                MemcardSave(0,-1);
                g_mission_completion_counts--;
                moby_set_flag_bit(g_moby_base_table + *(int *)((char *)st + 0x2C) * 256,1);
                g_state_frame_count = 0;
                g_no_first_completion_flag = 0;
                hero_set_state_value_c(1);
                moby_mark_flag_and_append_to_list(12);
            }
        } else if (fast_dec_word_timer(&st->timer)) {
            hrugis_finish_mission_reward_pal(object,0);
            g_hud_blink_timer_first = 0;
            g_hud_blink_timer_second = 0;
        }
    }
}

/* func_PAL_L10_00429B20, the PAL copy of func_L10_00424290: the same C, where the first call
   also releases the D_L10_001B1400/1404 objects and func_0027D330 takes 0x19 instead of 0x1E. */
void mission_second_update_pal(u8 *object) {
    u8 **objects;
    int count;
    int i;
    u8 *entry;
    void *group;
    int alive;

    if (g_mission_initialized == 0) {
        g_mission_initialized = 1;
        g_mission_state.f2C = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            entry = objects[i];
            switch (*(short *)(entry + 0xAA)) {
            case 0xCBE:
                entry_spawn_list_objects_with_flag_pal(entry, 1);
                break;
            case 0xF93:
                entry_spawn_list_objects_with_flag_pal(entry, 1);
                moby_scatter_group_on_radius(objects[i], g_spot_record_table + g_mission_state.idx * 128 + 0x30, 64.0f);
                moby_set_group_random_push(objects[i], g_spot_record_table + g_mission_state.idx * 128 + 0x30, 64.0f);
                hrugis_set_group_states(objects[i]);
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
    group = level_find_object_by_class_id(0xF93);
    alive = group ? group_count_alive(group) : 0;
    if (alive == 0) {
        hrugis_finish_mission_reward_pal(object, 1);
    }
    if (list_count_ready_objects(level_find_object_by_class_id(0xCBE)) == 0) {
        FadeToBlack(0x19);
        hero_set_state_value_c(0);
        hrugis_reset_mission_state(object);
    }
}

/* func_PAL_L10_00429D08, the PAL copy of func_L10_00424448: the same C, where the first call
   also releases the D_L10_001B1400/1404 objects. */
void mission_third_update_pal(void *object)
{
    unsigned char **entries;
    int i, count;

    if (!g_mission_initialized) {
        g_mission_progress_flag = 0;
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
    if (!list_count_ready_objects(level_find_object_by_class_id(0xF8E)))
        hrugis_finish_mission_reward_pal(object, 2);
}
