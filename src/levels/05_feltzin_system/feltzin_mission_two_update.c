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
extern void UpdateFeltzinMissionReward(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure(u8 *a0, s32 a1);

extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_feltzin_mission_index __attribute__((sda));
typedef struct { s32 count; u8 pad04[12]; s32 active; u8 pad14[24]; s32 reset; } FeltzinState;
extern u8 g_feltzin_challenge_state[];
extern u8 g_feltzin_timer[] __attribute__((section(".sdata")));
extern u8 *g_feltzin_enemy_table;

/* Controls the second Feltzin mission: sets up the scene once, then starts the reward when the
   timer is done or reports a failure when the time runs out. */
void feltzin_mission_two_update(Moby *moby)
{
    MissionTwoVars *vars = moby->pvars;
    u8 **objects;
    u32 count;
    s32 index;
    s32 objectCount;

    fast_dec_word_timer(g_feltzin_timer);
    if (g_feltzin_challenge_active == 0) {
        ((FeltzinState *)g_feltzin_challenge_state)->reset = 0;
        *(s32 *)g_feltzin_timer = 0x1C20;
        vars->timer = 0x1C20;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        objectCount = level_get_saved_value();
        if (objectCount > 0) {
            count = objectCount;
            do {
                Moby *object = *objects;

                if (object->oclass == 0x10F5 /* moby class 4341 */) {
                    f32 scale = 64.0f;

                    entry_spawn_list_objects_with_flag(object, 1);
                    index = ((FeltzinState *)g_feltzin_challenge_state)->count;
                    moby_scatter_group_on_radius(*objects, (u8 *)g_feltzin_enemy_table + (index << 7) + 0x30, scale);
                    index = ((FeltzinState *)g_feltzin_challenge_state)->count;
                    moby_set_group_random_push(*objects, (u8 *)g_feltzin_enemy_table + (index << 7) + 0x30, scale);
                }
                count--;
                objects++;
            } while (count != 0);
        }
    }
    if (((FeltzinState *)g_feltzin_challenge_state)->active == 0 && g_feltzin_mission_index >= 6) {
        UpdateFeltzinMissionReward(moby, 1);
        return;
    }
    if (fast_dec_word_timer((u8 *)vars + 0x44) != 0)
        feltzin_mission_handle_failure(moby, 1);
}
