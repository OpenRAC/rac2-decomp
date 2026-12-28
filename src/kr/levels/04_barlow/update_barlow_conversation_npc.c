#include "common.h"
#include "enums/item_id.h"
#include "missions.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "pvars/barlow_conversation_npc.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/save.h"

extern void snd_play_indexed_kr(int index);

extern RequestQueue g_request_queue_l04;
extern int g_current_game_mode_l04;
/* Shared conversation flags, as in barlow_hint_npc_update. */
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern u8 g_cheats;
/* Interface assumption: retain the incoming owner/key in a0. The current
 * linked wrapper is declared void(void), but its query forwards a live a0
 * key; removing this input is not independently justified. */
extern u32 g_object_state_flags_a __attribute__((nosda));
extern u8 g_visited_feltzin_system;
extern u8 g_bike_variant_flag __attribute__((nosda));
extern int g_current_map_index __attribute__((sda));
extern u8 g_saved_mission_flags[];

/* Advances the conversation states and turns the two manipulators toward the
 * hero or a periodically chosen idle target. */
void UpdateBarlowConversationNpc_kr(Moby *object) {
    Vec4 target, origin, delta;
    BarlowConversationNpcVars *data = object->pvars;
    unsigned int state;
    f32 rate, heading, yaw, pitch;
    f32 blend = 0.3f;
    int look;
    moby_reset_matching_effects(object);
    state = object->state;
    switch (state) {
    case 0:
    if (g_visited_feltzin_system) {
        DeleteMoby(object);
        return;
    }
    moby_reset_vars_defaults(object);
    if (g_object_state_flags_a & 0x800000) moby_set_state(object, 3, -1);
    else moby_set_state(object, 1, -1);
    break;
    case 1:
    if (hero_is_reachable_for_count(object, 10, 4.0f)) {
        level_apply_index_for_key(object);
        if (req_push_queue(&g_request_queue_l04, 0x37)) {
            req_launch_queued(&g_request_queue_l04);
            moby_set_state(object, 2, -1);
        }
    }
    break;
    case 2:
    g_weapon_wheel_slot_seven_l04[1] = 1;
    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
    }
    if (!game_is_either_mode_two()) {
        g_weapon_wheel_slot_seven_l04[1] = 0;
        object->in_view = 1;
        object->flags &= ~MOBY_HIDDEN;
        cam_skip_look_once();
        moby_set_state(object, 3, -1);
    }
    break;
    case 3:
    if (g_bike_variant_flag && hero_is_reachable_for_count(object, 10, 2.5f)) {
        level_apply_index_for_key(object);
        if (req_push_queue(&g_request_queue_l04, 0x39)) {
            req_push_queue(&g_request_queue_l04, 5);
            req_push_queue(&g_request_queue_l04, 0x3A);
            req_launch_queued(&g_request_queue_l04);
            game_set_slowdown_factor();
            moby_set_state(object, 4, -1);
        }
    }
    break;
    case 4:
    g_weapon_wheel_slot_seven_l04[1] = 1;
    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
    }
    if (!game_is_either_mode_two()) {
        g_weapon_wheel_slot_seven_l04[1] = 0;
        object->in_view = 1;
        object->flags &= ~MOBY_HIDDEN;
        level_set_visited(5);
        give_item(ITEM_BIKER_HELMET);
        snd_play_indexed_kr(5);
        if (object->mission != MISSION_NONE) {
            int channel = object->mission;
            if (!MISSION_IS_DONE(channel))
                mission_set_done(channel);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        } else {
            MemcardSave(0, -1);
        }
        DeleteMoby(object);
        return;
    }
    }
    if (object->state != 0) {
        if (object->next_seq == 0 && fast_dec_word_timer((int *)&data->timer_11C)) {
            data->timer_11C = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != 0) {
            anim_start_blended(object, 0, 0, 10);
        }
    }
    rate = 0.02f;
    look = 0;
    if (object->next_seq == 0) {
        look = 1;
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - object->position[0], g_hero.motion.body_center[1] - object->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 120;
            else
                fast_dec_word_timer((int *)&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&data->timer_118)) {
            data->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            heading = FastAddRotations(object->rot[2], math_random_float_range(-90.0f, 90.0f) * DEG(1));
            pitch = math_random_float_range(0.0f, 30.0f) * DEG(1);
            vec_build_spherical_offset(data->look_target, 6.0f, heading, pitch);
            FastVecAdd(data->look_target, data->look_target, object->position);
        }
        if (data->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate = 0.04f;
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
        /* This object's update computes pitch but only applies yaw. */
        if (pitch > DEG(30))
            pitch = DEG(30);
        else if (pitch < -DEG(30))
            pitch = -DEG(30);
        data->head_yaw = yaw * 0.6f;
        data->head_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats)
        data->unk_070 = 2.75f;
    joint_turn_update(object, data, 0, rate, blend);
    joint_turn_update(object, &data->head_turn, 1, rate, blend);
}
