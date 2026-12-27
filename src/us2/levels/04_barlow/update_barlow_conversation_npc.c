#include "common.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/save.h"
#include "vector_math.h"

#include "pvars/barlow_conversation_npc.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern RequestQueue g_request_queue_l04;
extern int g_current_game_mode_l04;
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern u8 g_cheats;
extern u32 g_object_state_flags_a __attribute__((nosda));
extern u8 g_level_event_flag_3;
extern u8 g_bike_variant_flag __attribute__((nosda));
extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern void level_set_flag(void);
extern void snd_play_indexed_us2(int);

/* Advances the conversation states and turns the two manipulators toward the
 * hero or a periodically chosen idle target. */
void UpdateBarlowConversationNpc_us2(Moby *moby) {
    Vec4 target, origin, delta;
    BarlowConversationNpcVars *vars = moby->pvars;
    unsigned int state;
    f32 rate, heading, yaw, pitch;
    f32 blend = 0.3f;
    int look;
    moby_reset_matching_effects(moby);
    state = moby->state;
    switch (state) {
    case 0:
    if (g_level_event_flag_3) {
        DeleteMoby(moby);
        return;
    }
    moby_reset_vars_defaults(moby);
    if (g_object_state_flags_a & 0x800000) moby_set_state(moby, 3, -1);
    else moby_set_state(moby, 1, -1);
    break;
    case 1:
    if (hero_is_reachable_for_count(moby, 10, 4.0f)) {
        level_apply_index_for_key((int)moby);
        if (req_push_queue(&g_request_queue_l04, 0x37)) {
            req_launch_queued(&g_request_queue_l04);
            moby_set_state(moby, 2, -1);
        }
    }
    break;
    case 2:
    g_weapon_wheel_slot_seven_l04[1] = 1;
    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
    }
    if (!game_is_either_mode_two()) {
        g_weapon_wheel_slot_seven_l04[1] = 0;
        moby->in_view = 1;
        moby->flags &= ~MOBY_HIDDEN;
        level_set_flag();
        moby_set_state(moby, 3, -1);
    }
    break;
    case 3:
    if (g_bike_variant_flag && hero_is_reachable_for_count(moby, 10, 2.5f)) {
        level_apply_index_for_key((int)moby);
        if (req_push_queue(&g_request_queue_l04, 0x39)) {
            req_push_queue(&g_request_queue_l04, 5);
            req_push_queue(&g_request_queue_l04, 0x3A);
            req_launch_queued(&g_request_queue_l04);
            game_set_slowdown_factor();
            moby_set_state(moby, 4, -1);
        }
    }
    break;
    case 4:
    g_weapon_wheel_slot_seven_l04[1] = 1;
    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
    }
    if (!game_is_either_mode_two()) {
        g_weapon_wheel_slot_seven_l04[1] = 0;
        moby->in_view = 1;
        moby->flags &= ~MOBY_HIDDEN;
        moby_mark_flag_and_append_to_list(5);
        help_unlock_entry(0x30);
        snd_play_indexed_us2(5);
        if (moby->mission != MISSION_NONE) {
            int channel = moby->mission;
            if (!(g_moby_group_flags[channel + g_current_map_index * 16] & 0x80))
                moby_mark_table_entry_flagged(channel);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        } else {
            MemcardSave(0, -1);
        }
        DeleteMoby(moby);
        return;
    }
    }
    if (moby->state != 0) {
        if (moby->next_seq == 0 && fast_dec_word_timer((int *)&vars->timer_11C)) {
            vars->timer_11C = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 0) {
            anim_start_blended(moby, 0, 0, 10);
        }
    }
    rate = 0.02f;
    look = 0;
    if (moby->next_seq == 0) {
        look = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                vars->timer_114 = 120;
            else
                fast_dec_word_timer((int *)&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&vars->timer_118)) {
            vars->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            heading = FastAddRotations(moby->rot[2], math_random_float_range(-90.0f, 90.0f) * DEG(1));
            pitch = math_random_float_range(0.0f, 30.0f) * DEG(1);
            vec_build_spherical_offset(vars->look_target, 6.0f, heading, pitch);
            FastVecAdd(vars->look_target, vars->look_target, moby->position);
        }
        if (vars->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate = 0.04f;
        } else {
            qcopy(&target, vars->look_target);
        }
    }
    if (look) {
        qcopy(&origin, moby->position);
        origin.f[2] += 2.0f;
        FastVecSub(&delta, &target, &origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > DEG(90))
            yaw = DEG(90);
        else if (yaw < -DEG(90))
            yaw = -DEG(90);
        /* This moby's update computes pitch but only applies yaw. */
        if (pitch > DEG(30))
            pitch = DEG(30);
        else if (pitch < -DEG(30))
            pitch = -DEG(30);
        vars->head_yaw = yaw * 0.6f;
        vars->head_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats)
        vars->unk_070 = 2.75f;
    joint_turn_update(moby, vars, 0, rate, blend);
    joint_turn_update(moby, &vars->head_turn, 1, rate, blend);
}
