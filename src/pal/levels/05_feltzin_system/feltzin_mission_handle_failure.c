#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionTwoPalVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 timer_44;
    /* 0x48 */ s32 timer_48;
} MissionTwoPalVars;

extern s32 fast_dec_word_timer(u8 *a0);
extern void FadeToBlack(s32 a0);
extern char *GetLocalizedString(s32 a0);
extern int level_l00_call_module_handler_with_arg_9_pal(s32 a0, s32 a1);
extern void entry_init_all_registered(void);
extern void feltzin_challenge_reset(u8 *a0);
extern s32 g_feltzin_failure_flag __attribute__((sda));

/* Either shuts the level's spawn state down and marks the reset flag, or asks the shared
   gadget lookup for one of the two fixed item strings and forwards it to the dispatcher. */
void feltzin_mission_handle_failure_pal(Moby *actor, s32 mission)
{
    MissionTwoPalVars *state = actor->pvars;

    if (fast_dec_word_timer(&state->timer_48) == 0) {
        if (mission == 1)
            level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0x10E1), -1);
        else if (mission == 3)
            level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0x10F6), -1);
    } else {
        /* The two stores are written against the retail order: 0x48 first. */
        state->timer_48 = 0x7D;
        state->timer_44 = 0x1770;
        FadeToBlack(0x19);
        feltzin_challenge_reset(actor);
        entry_init_all_registered();
        g_feltzin_failure_flag = 0;
    }
}

extern void music_Unpause(void);
extern void hero_set_state_value_a(s32 a0);
extern u8 **level_get_object_list(void);
extern s32 level_get_saved_value(void);
extern void entry_spawn_list_objects_with_flag_pal(u8 *a0, s32 a1);
extern void moby_scatter_group_on_radius(u8 *a0, u8 *a1, f32 f12);
extern void moby_set_group_random_push(u8 *a0, u8 *a1, f32 f12);
extern void feltzin_mission_reward_update_pal(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure_pal(Moby *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_feltzin_mission_index __attribute__((sda));
typedef struct { s32 count; u8 pad04[12]; s32 active; u8 pad14[24]; s32 reset; } FeltzinState;
extern u8 g_feltzin_challenge_state[];
extern u8 g_feltzin_timer[] __attribute__((section(".sdata")));
extern u8 *g_feltzin_enemy_table;

/* Second Feltzin mission: on the first frame starts the timer and spawns the listed objects, then watches for success or running out of time. */
void feltzin_mission_two_update_pal(Moby *actor)
{
    MissionTwoPalVars *state = actor->pvars;
    u8 **list;
    u32 count;
    s32 index;
    s32 found;

    fast_dec_word_timer(g_feltzin_timer);
    if (g_feltzin_challenge_active == 0) {
        ((FeltzinState *)g_feltzin_challenge_state)->reset = 0;
        *(s32 *)g_feltzin_timer = 0x1770;
        state->timer_44 = 0x1770;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        list = level_get_object_list();
        found = level_get_saved_value();
        if (found > 0) {
            count = found;
            do {
                u8 *entry = *list;

                if (*(s16 *)(entry + 0xAA) == 0x10F5) {
                    f32 scale = 64.0f;

                    entry_spawn_list_objects_with_flag_pal(entry, 1);
                    index = ((FeltzinState *)g_feltzin_challenge_state)->count;
                    moby_scatter_group_on_radius(*list, (u8 *)g_feltzin_enemy_table + (index << 7) + 0x30, scale);
                    index = ((FeltzinState *)g_feltzin_challenge_state)->count;
                    moby_set_group_random_push(*list, (u8 *)g_feltzin_enemy_table + (index << 7) + 0x30, scale);
                }
                count--;
                list++;
            } while (count != 0);
        }
    }
    if (((FeltzinState *)g_feltzin_challenge_state)->active == 0 && g_feltzin_mission_index >= 6) {
        feltzin_mission_reward_update_pal(actor, 1);
        return;
    }
    if (fast_dec_word_timer((u8 *)state + 0x44) != 0)
        feltzin_mission_handle_failure_pal(actor, 1);
}
