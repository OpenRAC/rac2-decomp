#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionTwoVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 timer;
} MissionTwoVars;

extern s32 fast_dec_word_timer(u8 *a0);
extern void music_Unpause(void);
extern void entry_init_all_registered(void);
extern void hero_set_state_value_a(s32 a0);
extern u8 **level_get_object_list(void);
extern s32 level_get_saved_value(void);
extern void entry_spawn_list_objects_with_flag(u8 *a0, s32 a1);
extern void moby_scatter_group_on_radius(u8 *a0, u8 *a1, f32 f12);
extern void moby_set_group_random_push(u8 *a0, u8 *a1, f32 f12);
extern void UpdateFeltzinMissionReward_us2(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure_us2(u8 *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_feltzin_mission_index __attribute__((sda));
typedef struct { s32 count; u8 pad04[12]; s32 active; u8 pad14[24]; s32 reset; } FeltzinState;
extern u8 g_feltzin_challenge_state[];
extern u8 g_feltzin_timer[] __attribute__((section(".sdata")));
extern u8 *g_feltzin_enemy_table;

/* Feltzin mission two: spawns this mission's targets on the first frame, then pays the reward
   once they are done or fails the mission when the timer runs out (USA v2.00). */
void feltzin_mission_two_update_us2(Moby *actor)
{
    MissionTwoVars *owner = actor->pvars;
    u8 **list;
    u32 count;
    s32 index;
    s32 found;

    fast_dec_word_timer(g_feltzin_timer);
    if (g_feltzin_challenge_active == 0) {
        ((FeltzinState *)g_feltzin_challenge_state)->reset = 0;
        *(s32 *)g_feltzin_timer = 0x1C20;
        owner->timer = 0x1C20;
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

                    entry_spawn_list_objects_with_flag(entry, 1);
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
        UpdateFeltzinMissionReward_us2(actor, 1);
        return;
    }
    if (fast_dec_word_timer((u8 *)owner + 0x44) != 0)
        feltzin_mission_handle_failure_us2(actor, 1);
}
