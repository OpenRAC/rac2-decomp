#include "common.h"
#include "globals/request_queue.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/ui.h"
#include "game/save.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowConversationNpcUpdateVars {
    /* 0x00 */ u8 pad_00[0x68];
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
} BarlowConversationNpcUpdateVars;

/* barlow_conversation_npc_update_pal, the PAL copy of UpdateBarlowConversationNpc: the same C with 50 Hz timers,
 * and the rate and blend scaled by 1.44 (1.2 squared) at each call. */

extern RequestQueue g_request_queue_l04;
extern int g_current_game_mode_l04;
/* Shared conversation flags, as in barlow_hint_npc_update. */
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern u8 g_cheats;
/* Interface assumption: retain the incoming owner/key in a0. The current
 * linked wrapper is declared void(void), but its query forwards a live a0
 * key; removing this input is not independently justified. */
extern void anim_start_blended_pal(void *, int, int, int);
extern u32 g_object_state_flags_a __attribute__((nosda));
extern u8 g_level_event_flag_3;
extern u8 g_bike_variant_flag __attribute__((nosda));
extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern void level_set_flag(void);
extern void game_set_slowdown_factor_pal(void);
extern void snd_play_indexed_pal(int);

/* Advances the conversation states and turns the two manipulators toward the
 * hero or a periodically chosen idle target. */
void barlow_conversation_npc_update_pal(Moby *moby) {
    Vec4 target, origin, delta;
    BarlowConversationNpcUpdateVars *vars = moby->pvars;
    unsigned int state;
    f32 rate, heading, yaw, pitch;
    f32 blend;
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
            game_set_slowdown_factor_pal();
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
        snd_play_indexed_pal(5);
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
            vars->timer_11C = FloatToInt(((math_random_float_range(1200.0f, 2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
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
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                vars->timer_114 = 100;
            else
                fast_dec_word_timer((int *)&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer((int *)&vars->timer_118)) {
            vars->timer_118 = FloatToInt(((math_random_float_range(180.0f, 300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            heading = FastAddRotations(moby->rot[2], math_random_float_range(-90.0f, 90.0f) * 0.017453294f);
            pitch = math_random_float_range(0.0f, 30.0f) * 0.017453294f;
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
        if (yaw > 1.5707965f)
            yaw = 1.5707965f;
        else if (yaw < -1.5707965f)
            yaw = -1.5707965f;
        /* This moby's update computes pitch but only applies yaw. */
        if (pitch > 0.52359885f)
            pitch = 0.52359885f;
        else if (pitch < -0.52359885f)
            pitch = -0.52359885f;
        vars->unk_68 = yaw * 0.6f;
        vars->unk_E8 = yaw * 0.4f;
    }
    if (g_cheats)
        vars->unk_70 = 2.75f;
    joint_turn_update(moby, vars, 0, rate * 1.44f, blend * 1.44f);
    joint_turn_update(moby, (u8 *)vars + 0x80, 1, rate * 1.44f, blend * 1.44f);
}
