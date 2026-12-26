#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowHintNpcUpdateVars {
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
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ s32 unk_120;
} BarlowHintNpcUpdateVars;

/* func_PAL_L04_0043ECD0, the PAL copy of func_L04_00439950: the same C at 50 Hz, with the timers
 * and blend times rescaled and both rates passed times 1.44 (6/5 squared). */

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; f32 f[4]; } BarlowVector;
extern u8 *g_moby_l04_pool MACRO_ADDR;
extern u8 g_request_l04_queue[];
extern int g_game_l04_mode MACRO_ADDR;
extern int g_cutscene_flags[] __attribute__((sda));
extern u8 g_unlocked_item_flags MACRO_ADDR;
extern void moby_reset_vars_defaults(void *);
extern int hero_is_reachable_for_count(void *, int, f32);
/* Interface assumption: retain the incoming owner/key in a0. The current
 * linked wrapper is declared void(void), but its query forwards a live a0
 * key; removing this input is not independently justified. */
extern void level_apply_index_for_key(int);
extern int req_push_queue(void *, int);
extern int req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern void moby_set_state(void *, int, int);
extern int fast_dec_word_timer(int *);
extern f32 math_random_float_range(f32, f32);
extern int FloatToInt(f32);
extern void anim_start_blended_pal(void *, int, int, int);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastVecLength(void *);
extern f32 FastAddRotations(f32, f32);
extern void vec_build_spherical_offset(void *, f32, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern f32 fast_subtract_rotations(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_update_eased_node(void *, void *, int, f32, f32);
extern u32 g_object_state_flags_b;
typedef union { u8 b[0x200]; u32 w[0x80]; } GameFlags;
extern u8 g_game_flag_table[];
extern void conversation_clear_target_on_talk(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void add_vectors(void *, void *, void *);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern char *GetLocalizedString(int);
extern void settings_store_four(int, int, int, int);
extern void menu_set_size_limits(int, int);
extern int request_begin_slot(int, int, int, int, unsigned char *);

/* Talking character that waits for the player, plays a conversation and a hint message once, then turns its head toward the player (PAL: 50 Hz timings). */
void barlow_hint_npc_update_pal(Moby *moby) {
    BarlowVector target, origin, delta;
    BarlowHintNpcUpdateVars *vars = moby->pvars;
    Moby *linked;
    int message;
    f32 rate;
    f32 blend;
    f32 heading, yaw, pitch;
    int look;
    conversation_clear_target_on_talk(moby);
    switch (moby->state) {
    case 0:
        linked = g_moby_l04_pool + vars->unk_120 * 256;
        linked->collision = 0;
        linked->in_view = 0;
        linked->flags |= MOBY_HIDDEN;
        moby_reset_vars_defaults(moby);
        if (g_object_state_flags_b & 0x20000000) moby_set_state(moby, 4, -1);
        else moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (hero_is_reachable_for_count(moby, 10, 6.5f)) {
            level_apply_index_for_key((int)moby);
            req_push_queue(g_request_l04_queue, 0x3D);
            req_launch_queued(g_request_l04_queue);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (g_game_l04_mode == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        g_cutscene_flags[1] = 1;
        if (!game_is_either_mode_two()) {
            g_cutscene_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            vec_scale_to_length(&target, moby->rot_rows, 4.0f);
            add_vectors(&origin, &target, moby->position);
            hero_reset_position_and_direction_pal(&target, g_hero.motion.rot, 0, 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (!((GameFlags *)g_game_flag_table)->b[0xA4]) {
            ((GameFlags *)g_game_flag_table)->b[0xA4] = 1;
            message = GetLocalizedString(0x1137);
            settings_store_four(message, 0, GetLocalizedString(0x1B64), 1);
            menu_set_size_limits(0x40, 0);
            request_begin_slot(4, 1, 10, 0, 0);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        break;
    }
    if (moby->state != 0) {
        if (moby->next_seq == 0 && fast_dec_word_timer((int *)&vars->timer_11C)) {
            vars->timer_11C = FloatToInt((math_random_float_range(1200.0f, 2400.0f) * 5.0f + 2.0f) * 0.16666667f);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 0) {
            anim_start_blended_pal(moby, 0, 0, 8);
        }
    }
    rate = 0.02f;
    blend = 0.3f;
    look = 0;
    if (moby->next_seq == 0) {
        look = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1])) < 1.5707964897155762f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                vars->timer_114 = 100;
            else
                fast_dec_word_timer((int *)&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&vars->timer_118)) {
            vars->timer_118 = FloatToInt((math_random_float_range(180.0f, 300.0f) * 5.0f + 2.0f) * 0.16666667f);
            heading = FastAddRotations(moby->rot[2], math_random_float_range(-90.0f, 90.0f) * 0.01745329424738884f);
            pitch = math_random_float_range(0.0f, 30.0f) * 0.01745329424738884f;
            vec_build_spherical_offset(vars->unk_100, 6.0f, heading, pitch);
            FastVecAdd(vars->unk_100, vars->unk_100, moby->position);
        }
        if (vars->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate = 0.04f;
            blend = 0.3f;
        } else {
            qcopy(&target, vars->unk_100);
        }
    }
    if (look) {
        qcopy(&origin, moby->position);
        origin.f[2] += 2.0f;
        FastVecSub(&delta, &target, &origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > 1.5707964897155762f)
            yaw = 1.5707964897155762f;
        else if (yaw < -1.5707964897155762f)
            yaw = -1.5707964897155762f;
        if (pitch > 0.174532949924469f)
            pitch = 0.174532949924469f;
        else if (pitch < -0.174532949924469f)
            pitch = -0.174532949924469f;
        vars->pitch = pitch;
        vars->unk_68 = yaw * 0.6f;
        vars->unk_E8 = yaw * 0.4f;
    }
    if (g_unlocked_item_flags)
        vars->unk_70 = 2.75f;
    moby_update_eased_node(moby, vars, 0, rate * 1.44f, blend * 1.44f);
    moby_update_eased_node(moby, (u8 *)vars + 0x80, 1, rate * 1.44f, blend * 1.44f);
}
