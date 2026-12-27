#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/message_mode.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "pvars/barlow_hint_npc.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/text.h"
#include "game/save.h"
#include "game/ui.h"

/* barlow_hint_npc_update_pal, the PAL copy of barlow_hint_npc_update: the same C at 50 Hz, with the timers
 * and blend times rescaled and both rates passed times 1.44 (6/5 squared). */

extern Moby *g_moby_pool_start_l04 MACRO_ADDR;
extern RequestQueue g_request_queue_l04;
extern int g_current_game_mode_l04 MACRO_ADDR;
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
/* Interface assumption: retain the incoming owner/key in a0. The current
 * linked wrapper is declared void(void), but its query forwards a live a0
 * key; removing this input is not independently justified. */
extern void anim_start_blended_pal(void *, int, int, int);
extern u32 g_object_state_flags_b;
extern u8 g_game_flag_table[];
extern void conversation_clear_target_on_talk(void *);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

/* Talking character that waits for the player, plays a conversation and a hint message once, then turns its head toward the player (PAL: 50 Hz timings). */
void barlow_hint_npc_update_pal(Moby *object) {
    Vec4 target, origin, delta;
    BarlowHintNpcVars *data = object->pvars;
    Moby *linked;
    int message;
    f32 rate;
    f32 blend;
    f32 heading, yaw, pitch;
    int look;
    conversation_clear_target_on_talk(object);
    switch (object->state) {
    case 0:
        linked = &g_moby_pool_start_l04[data->linked_moby];
        linked->collision = 0;
        linked->in_view = 0;
        linked->flags |= MOBY_HIDDEN;
        moby_reset_vars_defaults(object);
        if (g_object_state_flags_b & 0x20000000) moby_set_state(object, 4, -1);
        else moby_set_state(object, 1, -1);
        break;
    case 1:
        if (hero_is_reachable_for_count(object, 10, 6.5f)) {
            level_apply_index_for_key(object);
            req_push_queue(&g_request_queue_l04, 0x3D);
            req_launch_queued(&g_request_queue_l04);
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        g_weapon_wheel_slot_seven_l04[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l04[1] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            vec_scale_to_length(&target, object->rot_rows, 4.0f);
            add_vectors(&origin, &target, object->position);
            hero_reset_position_and_direction_pal(&target, g_hero.motion.rot, 0, 1);
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        if (!g_game_flag_table[PROGRESS_BARLOW_HINT_GIVEN]) {
            g_game_flag_table[PROGRESS_BARLOW_HINT_GIVEN] = 1;
            message = GetLocalizedString(TEXT_CONTINUE);
            settings_store_four(message, 0, GetLocalizedString(TEXT_RAC1_SAVE_HELP), 1);
            menu_set_size_limits(0x40, 0);
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_NOTICE, 0, 0);
            moby_set_state(object, 4, -1);
        }
        break;
    case 4:
        break;
    }
    if (object->state != 0) {
        if (object->next_seq == 0 && fast_dec_word_timer((int *)&data->timer_11C)) {
            data->timer_11C = FloatToInt((math_random_float_range(1200.0f, 2400.0f) * 5.0f + 2.0f) * 0.16666667f);
            if (object->next_seq != 1)
                anim_start_blended_pal(object, 1, 0, 8);
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != 0) {
            anim_start_blended_pal(object, 0, 0, 8);
        }
    }
    rate = 0.02f;
    blend = 0.3f;
    look = 0;
    if (object->next_seq == 0) {
        look = 1;
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - object->position[0], g_hero.motion.body_center[1] - object->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 100;
            else
                fast_dec_word_timer((int *)&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&data->timer_118)) {
            data->timer_118 = FloatToInt((math_random_float_range(180.0f, 300.0f) * 5.0f + 2.0f) * 0.16666667f);
            heading = FastAddRotations(object->rot[2], math_random_float_range(-90.0f, 90.0f) * DEG(1));
            pitch = math_random_float_range(0.0f, 30.0f) * DEG(1);
            vec_build_spherical_offset(data->look_target, 6.0f, heading, pitch);
            FastVecAdd(data->look_target, data->look_target, object->position);
        }
        if (data->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate = 0.04f;
            blend = 0.3f;
        } else {
            qcopy(&target, data->look_target);
        }
    }
    if (look) {
        qcopy(&origin, object->position);
        origin.f[2] += 2.0f;
        FastVecSub(&delta, &target, &origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), object->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > DEG(90))
            yaw = DEG(90);
        else if (yaw < -DEG(90))
            yaw = -DEG(90);
        if (pitch > DEG(10))
            pitch = DEG(10);
        else if (pitch < -DEG(10))
            pitch = -DEG(10);
        data->head_turn.goal[1] = pitch;
        data->head_turn.goal[2] = yaw * 0.6f;
        data->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats)
        data->head_turn.scale = 2.75f;
    joint_turn_update(object, &data->head_turn, 0, rate * 1.44f, blend * 1.44f);
    joint_turn_update(object, &data->neck_turn, 1, rate * 1.44f, blend * 1.44f);
}
