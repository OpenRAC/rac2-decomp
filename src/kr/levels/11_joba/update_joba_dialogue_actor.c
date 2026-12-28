#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_kr.h"
#include "missions.h"
#include "globals/request_queue.h"
#include "units.h"
#include "pvars/joba_dialogue_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/ui.h"
#include "game/save.h"

extern void msg_box_show_short_text_id_kr(int first, int second);

extern unsigned char g_has_charge_boots, g_cheats;
extern int g_object_state_flags_e NOT_SDA;
extern unsigned char g_level_event_flag_c NOT_SDA;
extern int g_current_game_mode_l11;
/* Both dialogue states set this gate before polling and clear it on exit. */
extern volatile int g_cinematic_phase_flag_l11[] MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_saved_mission_flags[];
extern RequestQueue g_request_queue_l11;

/* Updates the Joba Deser Rider who talks with the player. It waits until the player is near, plays two dialogue scenes, then leaves. While talking it turns its head to follow the player. */
void UpdateJobaDialogueActor_kr(Moby *moby) {
    float target[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    JobaDialogueActorVars *data = moby->pvars;
    int track, i;
    float speed, angle, pitch, heading;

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
        if (IsPointInCuboid(g_hero.motion.pos, data->cuboid_index)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l11, 0x70)) {
                req_launch_queued(&g_request_queue_l11);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_cinematic_phase_flag_l11[0] = 1;
        if (g_current_game_mode_l11 == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_cinematic_phase_flag_l11[0] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (g_level_event_flag_c &&
            IsPointInCuboid(g_hero.motion.pos, data->cuboid_index)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l11, 0x71)) {
                req_launch_queued(&g_request_queue_l11);
                game_set_slowdown_factor();
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        g_cinematic_phase_flag_l11[0] = 1;
        if (g_current_game_mode_l11 == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_cinematic_phase_flag_l11[0] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (!g_has_charge_boots) {
                give_item(ITEM_CHARGE_BOOTS);
                hero_equip_item(ITEM_CHARGE_BOOTS);
                msg_box_show_short_text_id_kr(TEXT_YOU_GOT_THE_CHARGE_BOOTS, -1);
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
        if (moby->next_seq == 1 && FastDecTimer(&data->timer_11E)) {
            data->timer_11E = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 1) {
            anim_start_blended(moby, 1, 0, 10);
        }
    }

    speed = 0.02f;
    track = 0;
    if (moby->next_seq == 1) {
        track = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2],
                fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                              g_hero.motion.body_center[1] - moby->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 120;
            else
                fast_dec_word_timer(&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&data->timer_118)) {
            data->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            heading = FastAddRotations(moby->rot[2],
                math_random_float_range(-90.0f, 90.0f) * DEG(1));
            angle = math_random_float_range(0.0f, 30.0f);
            vec_build_spherical_offset(data->look_target, 6.0f, heading, angle * DEG(1));
            FastVecAdd(data->look_target, data->look_target, moby->position);
        }
        if (data->timer_114) {
            qcopy(target, g_hero.motion.body_center);
            speed = 0.04f;
        } else {
            qcopy(target, data->look_target);
        }
    }

    if (track) {
        qcopy(origin, moby->position);
        origin[2] += 2.0f;
        FastVecSub(delta, target, origin);
        angle = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (angle > DEG(90))
            angle = DEG(90);
        else if (angle < -DEG(90))
            angle = -DEG(90);
        if (pitch > DEG(30))
            pitch = DEG(30);
        else if (pitch < -DEG(30))
            pitch = -DEG(30);
        data->head_turn.goal[1] = pitch;
        data->head_turn.goal[2] = angle * 0.6f;
        data->neck_turn.goal[2] = angle * 0.4f;
    }
    if (g_cheats)
        data->head_turn.scale = 2.75f;
    for (i = 0; i < 2; i++)
        joint_turn_update(moby, (unsigned char *)data + i * 0x80, i, speed, 0.3f);
}
