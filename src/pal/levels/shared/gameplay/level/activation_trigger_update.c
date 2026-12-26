#include "names.h"
/* func_PAL_L01_00404E70, the PAL copy of func_L01_003FFFE8: the same C, where rename func_L00_002B9D60 becomes func_PAL_L00_002B9CD8; rename func_L00_00303530 becomes func_PAL_L00_00305110; rename func_002F5CC8 becomes func_PAL_002F6C18; rename func_002AF0A8 becomes func_PAL_002AFC10; rename func_L01_002BEB90 becomes func_PAL_L01_002BEC60. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ActivationTriggerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 request;
    /* 0x14 */ s32 request_key;
    /* 0x18 */ s32 unk_18;
} ActivationTriggerVars;

extern float math_random_float_range(float, float);
extern float FastCos(float);
extern int func_001163B0(void);

extern int g_current_map_index __attribute__((sda));

extern void moby_set_state(char *, int, int);

/* revives the round a moby belongs to and drops what it was carrying */
extern void STUB_printf(void *, int);
extern void DeleteMoby(void *);
extern int coll_point_inside_region(void *, int);
extern void FadeToBlack(int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void load_scene_chunk_pal(int, int);
extern int req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern void game_set_slowdown_factor_pal(void);
extern int game_is_either_mode_two(void);
extern void moby_mark_flag_and_append_to_list(int);
extern void snd_play_indexed_pal(int);
extern void moby_mark_table_entry_flagged(int);
extern void level_capture_checkpoint_state(void *, void *);
extern void hero_start_move_state_walk_or_run(int);
extern s32 SetHeroMoveState_pal(int, int);
extern void script_queue_keyed_request(int, int);
extern int MemcardSave(int, int);
extern unsigned char g_moby_group_flags[];

/* Level data, at another address in each level that has this function. The trigger flag is
   read at an offset from its owner: retail never moves it into a delay slot. */
extern int g_activation_trigger_scene_flags[] __attribute__((sda));
extern char g_str_activation_trigger_no_region[];
extern char ref_L01_003FFFE8_02[];
extern char g_str_activation_trigger_no_scene_chunk[];
extern char g_str_activation_trigger_no_group[];
extern char *g_activation_trigger_cuboid_table __attribute__((sda));
extern char g_activation_trigger_request_queue[];
extern int g_activation_trigger_scene_launched __attribute__((sda));

/* a trigger moby: reports bad setup, waits to be activated, plays its effects and removes itself */
void activation_trigger_update_pal(Moby *moby)
{
    ActivationTriggerVars *vars = moby->pvars;
    int active;

    switch (moby->state) {
    case 0:
        if (*(int *)vars == -1)
            STUB_printf(g_str_activation_trigger_no_region, moby->uid);
        if (vars->unk_04 == -1)
            STUB_printf(ref_L01_003FFFE8_02, moby->uid);
        if (vars->unk_08 == -1)
            STUB_printf(g_str_activation_trigger_no_scene_chunk, moby->uid);
        if (moby->mission != MISSION_NONE) {
            if (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 128) {
                DeleteMoby(moby);
                break;
            }
        } else
            STUB_printf(g_str_activation_trigger_no_group, moby->uid);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        active = 0;
        if (moby->unk_BC ||
            (*(int *)vars != -1 && coll_point_inside_region(&g_hero.motion, *(int *)vars) &&
             (vars->unk_18 || g_hero.grounded_frames)))
            active = 1;
        if (active) {
            int ready;

            moby->update_dist = 255;
            FadeToBlack(17);
            if (vars->unk_0C != -1) {
                char *spawn_entry = g_activation_trigger_cuboid_table + (vars->unk_0C << 7);

                hero_reset_position_and_direction_pal(spawn_entry + 0x30, spawn_entry + 0x70, 0xffffffff, 1);
            }
            if (vars->unk_08 != -1)
                load_scene_chunk_pal(vars->unk_08, 0);
            ready = 1;
            if (g_current_map_index == 8 && vars->unk_04 == 0) {
                if (req_push_queue(g_activation_trigger_request_queue, 0x57)) {
                    req_push_queue(g_activation_trigger_request_queue, 9);
                    req_push_queue(g_activation_trigger_request_queue, 0x58);
                    req_launch_queued(g_activation_trigger_request_queue);
                    game_set_slowdown_factor_pal();
                    g_activation_trigger_scene_launched = 1;
                } else
                    ready = 0;
            }
            if (ready)
                moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        g_activation_trigger_scene_flags[1] = 1;
        if (!game_is_either_mode_two()) {
            g_activation_trigger_scene_flags[1] = 0;
            if (vars->unk_06 != -1) {
                moby_mark_flag_and_append_to_list(vars->unk_06);
                snd_play_indexed_pal(vars->unk_06);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->mission != MISSION_NONE) {
            int group_index = moby->mission;

            if (!(g_moby_group_flags[group_index + (g_current_map_index << 4)] & 128)) {
                moby_mark_table_entry_flagged(group_index);
                level_capture_checkpoint_state(moby->position, moby->rot);
            }
        }
        hero_start_move_state_walk_or_run(0);
        SetHeroMoveState_pal(0, 1);
        script_queue_keyed_request(vars->request_key, vars->request);
        MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}

extern void moby_set_state(char *, int, int);

extern float FastCos(float);
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
typedef struct {
    char data[0x18];
    char *target;
    char end[0x14];
} ParticleEffectSlot;
extern ParticleEffectSlot g_particle_l01_effect_slots[];

