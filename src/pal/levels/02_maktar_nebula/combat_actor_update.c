#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/render.h"
#include "game/camera.h"
/* combat_actor_update_pal, the PAL copy of combat_actor_update: the same C, where rename swaying_actor_update becomes swaying_actor_update_pal; rename anim_start_blended becomes anim_start_blended_pal; rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename moby_set_anim_type_three becomes moby_set_anim_type_three_pal; rename actor_tear_down becomes actor_tear_down_pal; rename moby_step_at_own_position_factor becomes moby_step_at_own_position_factor_pal; rename moby_turn_toward_nearby_enemy becomes moby_turn_toward_nearby_enemy_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename moby_step_controller becomes moby_step_controller_pal. */
/* combat_actor_update_pal: the combat actor update (animation, steering and attack states).
   Its own unit for -frac2-hazard-labels: two branches target the mtc1 hazard nop. */
#include "pvars/combat_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern void swaying_actor_update_pal(char *);
extern void actor_update_hit_timer(char *);
extern void actor_record_position_history(char *);
extern void actor_tear_down_pal(char *);
extern void actor_pick_approach_point(char *, char *);
extern void actor_save_state_and_switch(char *);
extern int moby_turn_toward_nearby_enemy_pal(char *);
extern char *arena_get_camera_point(char *);
extern s32 arena_get_state_word(char *);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern void widget_submit_effects(char *);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int moby_step_controller_pal(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);


/* Update the combat actor's animation, steering and attack-state transitions. */
void combat_actor_update_pal(Moby *object) {
    float target[4] __attribute__((aligned(16)));
    CombatActorVars *state;
    Moby *target_object;
    int flags;
    float heading;
    float distance;
    float angle;
    float animation_frame;
    unsigned char phase;

    phase = object->state;
    if (phase == 1) return;
    if (object == 0) return;
    if (phase == MOBY_FREE) return;
    if (phase == MOBY_DELETED) return;
    state = object->pvars;
    swaying_actor_update_pal(object);
    phase = object->state;
    if (phase == 1 || phase == MOBY_FREE || phase == MOBY_DELETED) return;
    if (state->unk_4EA == 0) {
        state->aim_moby = 0;
        if (object->behavior == COMBAT_ACTOR_FIGHTS) {
            moby_set_state(object, 4, COMBAT_ACTOR_WANDERS);
            if (math_random_int_below(2)) {
                if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8);
            } else if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8);
        }
    }
    if (state->aim_moby != 0) {
        vec_copy(target, (state->aim_moby->position));
        target_object = state->aim_moby;
        heading = fast_arc_tan(target_object->position[0] - object->position[0],
                                target_object->position[1] - object->position[1]);
    } else {
        vec_copy(target, &g_hero.motion);
        heading = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                g_hero.motion.pos[1] - object->position[1]);
    }
    distance = vec_distance_xy(object->position, target);
    switch (object->behavior) {
    case COMBAT_ACTOR_WANDERS:
        if (flag_set_second_pending(object)) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            object->command = 0;
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)),
                         PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            actor_pick_approach_point(object, arena_get_camera_point(object->parent));
            object->state_time = 10000;
        }
        if (object->command == 1 && object->state_time > 250) {
            switch (math_random_int_below(5)) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8); break;
            case 2: if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object, 6, 0, 8); break;
            case 4: if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, 8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (state->unk_4EA != 0) {
            moby_set_state(object, COMBAT_ACTOR_PAUSES, COMBAT_ACTOR_FIGHTS);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 8);
            } else if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 8);
        }
        angle = fast_arc_tan(target[0] - object->position[0],
                             target[1] - object->position[1]);
        angle = FastDiffRots(object->rot[2], angle);
        if (angle > DEG(160)) actor_save_state_and_switch(object);
        if (object->command == 0 && vec_distance_xy(object->position, state->target) < 0.5f)
            object->command = 1;
        else
            moby_turn_toward_target_l01_pal(object, state->target);
        break;
    case COMBAT_ACTOR_WAS_HIT:
        flags = moby_dispatch_action_by_kind(object, &state->reaction.fade.timer);
        if ((object->seq == 16 && math_random_int_below(30) == 0) || (flags & 1)) {
            moby_set_anim_type_three_pal(object, 0, -1);
            actor_tear_down_pal(object);
        } else if (flags & 2)
            moby_set_state(object, COMBAT_ACTOR_CHASES, COMBAT_ACTOR_FIGHTS);
        break;
    }
    switch (object->state) {
    case COMBAT_ACTOR_STANDS:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 0);
            state->move.area_path = -1;
        }
        if (object->command == 0 &&
            object->state_time > state->state_frames) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 8);
            object->command = 1;
        } else if (object->command == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent))) {
                moby_set_state(object, 4, COMBAT_ACTOR_WANDERS);
                state->move.area_path = cam_hook_return_minus_one(object->parent);
            }
            moby_turn_toward_target_l01_pal(object, arena_get_camera_point(object->parent));
        }
        break;
    case COMBAT_ACTOR_PAUSES:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, COMBAT_ACTOR_CHASES, -1);
        break;
    case COMBAT_ACTOR_IS_THROWN:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                         PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
        }
        moby_step_at_own_position_factor_pal(object, heading);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, state->next_state, state->sub_state);
        break;
    case COMBAT_ACTOR_CHASES:
        if (flag_set_first_pending(object) && object->next_seq != 11)
            anim_start_blended_pal(object, 11, 0, 12);
        if (object->seq == 8 && distance > 15.0f) {
            if (object->next_seq != 11) anim_start_blended_pal(object, 11, 0, 3);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                         PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        } else if (object->seq == 11 && distance < 7.0f) {
            if (object->next_seq != 8) anim_start_blended_pal(object, 8, 0, 3);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(2)),
                         PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        }
        if (distance < 2.8f &&
            FastDiffRots(object->rot[2],
                          fast_arc_tan(target[0] - object->position[0],
                                        target[1] - object->position[1])) < DEG(22)) {
            moby_set_state(object, COMBAT_ACTOR_HITS, -1);
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 4, 2);
            state->burst_shots = 0;
        } else if (distance > 2.8f) {
            if (!moby_turn_toward_nearby_enemy_pal(object))
                moby_turn_toward_target_and_step_pal(object, target, state->turn_direction);
        } else
            moby_step_controller_pal(object, object->position, heading);
        angle = fast_arc_tan(target[0] - object->position[0],
                             target[1] - object->position[1]);
        angle = FastDiffRots(object->rot[2], angle);
        if (angle > DEG(160)) actor_save_state_and_switch(object);
        break;
    case COMBAT_ACTOR_HITS:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->range = 8.0f;
            if (g_hero.damage_source_moby == object) {
                moby_set_state(object, COMBAT_ACTOR_CELEBRATES, -1);
                if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 6);
            } else moby_set_state(object, COMBAT_ACTOR_CHASES, -1);
        }
        animation_frame = moby_get_anim_value(object);
        if (object->seq == 12) {
            if (animation_frame >= 19.0f && animation_frame <= 25.0f) {
                coll_test_hit_at_bone(object, 0, 0.35f, (float)state->info.damage, 0x10001, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(object, 1, 0.15f, (float)state->info.damage, 0x10001, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(object, 2, 0.15f, (float)state->info.damage, 0x10001, 1.0f, 0, 1, 0);
            }
            if (object->seq == 12 && animation_frame >= 17.0f && animation_frame <= 25.0f) {
                gfx_add_draw_callback_first((void (*)(void *))widget_submit_effects, object);
                actor_record_position_history(object);
                state->range = 25.0f;
            }
        }
        moby_step_controller_pal(object, object->position, heading);
        break;
    case COMBAT_ACTOR_CELEBRATES:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, COMBAT_ACTOR_CHASES, -1);
        break;
    }
    actor_update_hit_timer(object);
}
