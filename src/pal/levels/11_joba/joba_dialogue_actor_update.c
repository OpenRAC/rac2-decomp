#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/item_id.h"
#include "missions.h"
#include "globals/request_queue.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/animation.h"
/* joba_dialogue_actor_update_pal, the PAL copy of UpdateJobaDialogueActor: the same C, where two FloatToInt inputs get the
   50 Hz scale, 10 becomes 8, 120 becomes 100, and the speed and 0.3f passed to joint_turn_update are scaled by 1.44f. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_dialogue_actor.h"

/* The private data of the object, as far as this file uses it. */

extern void game_set_slowdown_factor_pal(void);
extern void msg_box_show_short_text_id_pal(int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern unsigned char g_has_charge_boots, g_cheats;
extern int g_object_state_flags_e NOT_SDA;
extern unsigned char g_level_event_flag_c NOT_SDA;
extern int g_current_game_mode_l11;
/* Both dialogue states set the gate g_level_state_flags[2] before polling and clear it on exit. */
extern int g_level_state_flags[] __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_saved_mission_flags[];
extern RequestQueue g_request_queue_l11;

/* Updates the Joba Deser Rider who talks with the player. It waits until the player is near, plays two
   dialogue scenes, then leaves. While talking it turns its head to follow the player (PAL: 50 Hz timings). */
void joba_dialogue_actor_update_pal(Moby *moby) {
    float target[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    JobaDialogueActorVars *vars = moby->pvars;
    int track;
    float speed, blend, angle, pitch, heading;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        if (g_has_charge_boots) {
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
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l11, 0x70)) {
                req_launch_queued(&g_request_queue_l11);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_level_state_flags[2] = 1;
        if (g_current_game_mode_l11 == 2) {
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
            IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l11, 0x71)) {
                req_launch_queued(&g_request_queue_l11);
                game_set_slowdown_factor_pal();
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        g_level_state_flags[2] = 1;
        if (g_current_game_mode_l11 == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_level_state_flags[2] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (!g_has_charge_boots) {
                give_item(ITEM_CHARGE_BOOTS);
                hero_equip_item(ITEM_CHARGE_BOOTS);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_THE_CHARGE_BOOTS, -1);
                if (moby->mission != MISSION_NONE) {
                    if (!MISSION_IS_DONE(moby->mission))
                        mission_set_done(moby->mission);
                    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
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
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2],
                fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                              g_hero.motion.body_center[1] - moby->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                vars->timer_114 = 100;
            else
                fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt((math_random_float_range(180.0f, 300.0f) * 5.0f + 2.0f) * 0.16666667f);
            heading = FastAddRotations(moby->rot[2],
                math_random_float_range(-90.0f, 90.0f) * 0.017453294f);
            angle = math_random_float_range(0.0f, 30.0f);
            vec_build_spherical_offset(vars->look_target, 6.0f, heading, angle * 0.017453294f);
            FastVecAdd(vars->look_target, vars->look_target, moby->position);
        }
        if (vars->timer_114) {
            qcopy(target, g_hero.motion.body_center);
            speed = 0.04f;
            blend = 0.3f;
        } else {
            qcopy(target, vars->look_target);
        }
    }

    if (track) {
        qcopy(origin, moby->position);
        origin[2] += 2.0f;
        FastVecSub(delta, target, origin);
        angle = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (angle > 1.5707965f)
            angle = 1.5707965f;
        else if (angle < -1.5707965f)
            angle = -1.5707965f;
        if (pitch > 0.52359885f)
            pitch = 0.52359885f;
        else if (pitch < -0.52359885f)
            pitch = -0.52359885f;
        vars->head_turn.goal[1] = pitch;
        vars->head_turn.goal[2] = angle * 0.6f;
        vars->neck_turn.goal[2] = angle * 0.4f;
    }
    if (g_cheats)
        vars->head_turn.scale = 2.75f;
    {
        float scale = 1.44f;
        float step = speed * scale;
        float rate = blend * scale;
        joint_turn_update(moby, vars, 0, step, rate);
        joint_turn_update(moby, (unsigned char *)vars + 0x80, 1, step, rate);
    }
}
