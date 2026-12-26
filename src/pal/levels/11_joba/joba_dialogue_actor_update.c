#include "names.h"
/* func_PAL_L11_003FCA30, the PAL copy of func_L11_003F8510: the same C, where two func_00283CF0 inputs get the
   50 Hz scale, 10 becomes 8, 120 becomes 100, and the speed and 0.3f passed to func_002AEC48 are scaled by 1.44f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaDialogueActorUpdateVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 pitch;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x74];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
} JobaDialogueActorUpdateVars;

extern void moby_reset_matching_effects(void *);
extern void moby_reset_vars_defaults(void *);
extern int IsPointInCuboid(void *, int);
extern void level_apply_index_for_key(int);
extern int req_push_queue(void *, int);
extern int req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern void game_set_slowdown_factor_pal(void);
extern void moby_set_state(void *, int, int);
extern void help_unlock_entry(int);
extern int moby_handle_request_slot_state(int);
extern void value_set_entry_by_index_pal(int, int);
extern void moby_mark_table_entry_flagged(int);
extern void level_capture_checkpoint_state(void *, void *);
extern int MemcardSave(int, int);
extern void DeleteMoby(void *);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern void anim_start_blended_pal(void *, int, int, int);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastVecLength(void *);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float fast_subtract_rotations(float, float);
extern float vec_length_xy(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern unsigned char g_action_flag, g_unlocked_item_flags;
extern int g_object_state_flags_e NOT_SDA;
extern unsigned char g_level_event_flag_c NOT_SDA;
extern int g_arena_state;
/* Both dialogue states set the gate D_L11_001B32E0[2] before polling and clear it on exit. */
extern int g_level_state_flags[] __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_moby_group_flags[][16];
extern unsigned char g_request_l11_queue[];

/* Updates the Joba Deser Rider who talks with the player. It waits until the player is near, plays two
   dialogue scenes, then leaves. While talking it turns its head to follow the player (PAL: 50 Hz timings). */
void joba_dialogue_actor_update_pal(Moby *moby) {
    float target[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    JobaDialogueActorUpdateVars *vars = moby->pvars;
    int track;
    float speed, blend, angle, pitch, heading;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        if (g_action_flag) {
            DeleteMoby(moby);
            return;
        }
        {
            moby_reset_vars_defaults(moby);
            if (g_object_state_flags_e & 0x10000)
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (IsPointInCuboid((&g_hero.motion), vars->cuboid_index)) {
            level_apply_index_for_key((int)moby);
            if (req_push_queue(g_request_l11_queue, 0x70)) {
                req_launch_queued(g_request_l11_queue);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_level_state_flags[2] = 1;
        if (g_arena_state == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_level_state_flags[2] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (g_level_event_flag_c &&
            IsPointInCuboid((&g_hero.motion), vars->cuboid_index)) {
            level_apply_index_for_key((int)moby);
            if (req_push_queue(g_request_l11_queue, 0x71)) {
                req_launch_queued(g_request_l11_queue);
                game_set_slowdown_factor_pal();
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        g_level_state_flags[2] = 1;
        if (g_arena_state == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_level_state_flags[2] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (!g_action_flag) {
                help_unlock_entry(0x36);
                moby_handle_request_slot_state(0x36);
                value_set_entry_by_index_pal(0x1232, -1);
                if (moby->mission != MISSION_NONE) {
                    if (!(g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
                        moby_mark_table_entry_flagged(moby->mission);
                    level_capture_checkpoint_state((&g_hero.motion), (g_hero.motion.rot));
                } else {
                    MemcardSave(0, -1);
                }
            }
            DeleteMoby(moby);
            return;
        }
        break;
    }

    if (moby->state != 0) {
        if (moby->next_seq == 1 && FastDecTimer(&vars->timer_11E)) {
            vars->timer_11E = FloatToInt((math_random_float_range(1200.0f, 2400.0f) * 5.0f + 2.0f) * 0.16666667f);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 1) {
            anim_start_blended_pal(moby, 1, 0, 8);
        }
    }

    speed = 0.02f;
    blend = 0.3f;
    track = 0;
    if (moby->next_seq == 1) {
        track = 1;
        if (vec_distance_xy(moby->position, (&g_hero.motion)) < 8.0f &&
            FastDiffRots(moby->rot[2],
                fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                              g_hero.motion.body_center[1] - moby->position[1])) < 1.5707964897155762f) {
            if (FastVecLength((g_hero.motion.displacement)) > 0.01f)
                vars->timer_114 = 100;
            else
                fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt((math_random_float_range(180.0f, 300.0f) * 5.0f + 2.0f) * 0.16666667f);
            heading = FastAddRotations(moby->rot[2],
                math_random_float_range(-90.0f, 90.0f) * 0.01745329424738884f);
            angle = math_random_float_range(0.0f, 30.0f);
            vec_build_spherical_offset(vars->unk_100, 6.0f, heading, angle * 0.01745329424738884f);
            FastVecAdd(vars->unk_100, vars->unk_100, moby->position);
        }
        if (vars->timer_114) {
            qcopy(target, g_hero.motion.body_center);
            speed = 0.04f;
            blend = 0.3f;
        } else {
            qcopy(target, vars->unk_100);
        }
    }

    if (track) {
        qcopy(origin, moby->position);
        origin[2] += 2.0f;
        FastVecSub(delta, target, origin);
        angle = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (angle > 1.5707964897155762f)
            angle = 1.5707964897155762f;
        else if (angle < -1.5707964897155762f)
            angle = -1.5707964897155762f;
        if (pitch > 0.523598849773407f)
            pitch = 0.523598849773407f;
        else if (pitch < -0.523598849773407f)
            pitch = -0.523598849773407f;
        vars->pitch = pitch;
        vars->unk_68 = angle * 0.6f;
        vars->unk_E8 = angle * 0.4f;
    }
    if (g_unlocked_item_flags)
        vars->unk_70 = 2.75f;
    {
        float scale = 1.44f;
        float step = speed * scale;
        float rate = blend * scale;
        moby_update_eased_node(moby, vars, 0, step, rate);
        moby_update_eased_node(moby, (unsigned char *)vars + 0x80, 1, step, rate);
    }
}
