#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HintNpcVars {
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
} HintNpcVars;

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
extern void anim_start_blended(void *, int, int, int);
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
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern char *GetLocalizedString(int);
extern void settings_store_four(int, int, int, int);
extern void menu_set_size_limits(int, int);
extern int request_begin_slot(int, int, int, int, unsigned char *);

/* Runs a talking character: waits for the hero to come close, plays the dialogue, then shows a message and sets a game flag, while the head follows the hero. */
void barlow_hint_npc_update(Moby *object) {
    BarlowVector target, origin, delta;
    HintNpcVars *data = object->pvars;
    Moby *linked;
    int message;
    f32 rate;
    f32 blend = 0.3f;
    f32 heading, yaw, pitch;
    int look;
    conversation_clear_target_on_talk(object);
    switch (object->state) {
    case 0:
        linked = g_moby_l04_pool + data->unk_120 * 256;
        linked->collision = 0;
        linked->in_view = 0;
        linked->flags |= MOBY_HIDDEN;
        moby_reset_vars_defaults(object);
        if (g_object_state_flags_b & 0x20000000) moby_set_state(object, 4, -1);
        else moby_set_state(object, 1, -1);
        break;
    case 1:
        if (hero_is_reachable_for_count(object, 10, 6.5f)) {
            level_apply_index_for_key((int)object);
            req_push_queue(g_request_l04_queue, 0x3D);
            req_launch_queued(g_request_l04_queue);
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        if (g_game_l04_mode == 2) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        g_cutscene_flags[1] = 1;
        if (!game_is_either_mode_two()) {
            g_cutscene_flags[1] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            vec_scale_to_length(&target, object->rot_rows, 4.0f);
            add_vectors(&origin, &target, object->position);
            hero_reset_position_and_direction(&target, g_hero.motion.rot, 0, 1);
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        if (!((GameFlags *)g_game_flag_table)->b[0xA4]) {
            ((GameFlags *)g_game_flag_table)->b[0xA4] = 1;
            message = GetLocalizedString(0x1137);
            settings_store_four(message, 0, GetLocalizedString(0x3296), 1);
            menu_set_size_limits(0x40, 0);
            request_begin_slot(4, 1, 10, 0, 0);
            moby_set_state(object, 4, -1);
        }
        break;
    case 4:
        break;
    }
    if (object->state != 0) {
        if (object->next_seq == 0 && fast_dec_word_timer((int *)&data->timer_11C)) {
            data->timer_11C = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
            if (object->next_seq != 1)
                anim_start_blended(object, 1, 0, 10);
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != 0) {
            anim_start_blended(object, 0, 0, 10);
        }
    }
    rate = 0.02f;
    look = 0;
    if (object->next_seq == 0) {
        look = 1;
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - object->position[0], g_hero.motion.body_center[1] - object->position[1])) < 1.5707964897155762f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 120;
            else
                fast_dec_word_timer((int *)&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&data->timer_118)) {
            data->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            heading = FastAddRotations(object->rot[2], math_random_float_range(-90.0f, 90.0f) * 0.01745329424738884f);
            pitch = math_random_float_range(0.0f, 30.0f) * 0.01745329424738884f;
            vec_build_spherical_offset(data->unk_100, 6.0f, heading, pitch);
            FastVecAdd(data->unk_100, data->unk_100, object->position);
        }
        if (data->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate = 0.04f;
        } else {
            qcopy(&target, data->unk_100);
        }
    }
    if (look) {
        qcopy(&origin, object->position);
        origin.f[2] += 2.0f;
        FastVecSub(&delta, &target, &origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), object->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > 1.5707964897155762f)
            yaw = 1.5707964897155762f;
        else if (yaw < -1.5707964897155762f)
            yaw = -1.5707964897155762f;
        if (pitch > 0.174532949924469f)
            pitch = 0.174532949924469f;
        else if (pitch < -0.174532949924469f)
            pitch = -0.174532949924469f;
        data->pitch = pitch;
        data->unk_68 = yaw * 0.6f;
        data->unk_E8 = yaw * 0.4f;
    }
    if (g_unlocked_item_flags)
        data->unk_70 = 2.75f;
    moby_update_eased_node(object, data, 0, rate, blend);
    moby_update_eased_node(object, (u8 *)data + 0x80, 1, rate, blend);
}
