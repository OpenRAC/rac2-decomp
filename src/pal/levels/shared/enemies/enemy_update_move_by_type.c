#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
/* enemy_update_move_by_type_pal, the PAL copy of enemy_update_move_by_type: the same C, where rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename moby_step_at_own_position_factor becomes moby_step_at_own_position_factor_pal; rename moby_step_at_own_position becomes moby_step_at_own_position_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal. */
/* enemy_update_move_by_type_pal from hero_update_frame_input.c: dispatches on the object's byte at +0x42.
 * Its own unit: the velocity snapshot needs -frac2-qcopy -frac2-qcopy-barrier, and the
 * selector switch's jump table is this unit's only .rodata.
 */
#include "pvars/protopet.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_approach_target_with_direction_mode(float *, float *, int, float, float, float, float);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern int moby_step_at_own_position_factor_pal(unsigned char *, float);
extern int moby_step_at_own_position_pal(char *);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern CollisionHit g_collision_hit_l18;

/* Moves an enemy for one frame by what its current animation is doing: walking, turning, jumping or flying (PAL: 50 Hz timings). */
void enemy_update_move_by_type_pal(Moby *object)
{
    VecQuad local[1];
    ProtopetVars *state = object->pvars;
    int mode;
    float scale, heading;

    state->move.flags &= ~2;
    mode = object->seq;
    if (mode == -1) mode = object->next_seq;
    switch (mode) {
    case 0: case 1: case 2: case 3: case 6: case 7: case 8: case 10:
        if (object->state == PROTOPET_TURNS && object->seq == 2) {
            float phase = moby_get_anim_value(object);
            if (phase > 4.0f && phase < 22.0f) {
                hero_set_control_motion_and_step(object, state->move.velocity);
                state->move.velocity[2] -= state->move.gravity;
                return;
            }
            if (!(object->anim_speed == -1.0f && phase <= 4.0f)) return;
            moby_step_at_own_position_pal(object);
            return;
        }
        if (object->state == PROTOPET_FOLLOWS_PATH) {
            float *rotation;
            if (object->command == 0) return;
            FastVecSub(local, state->point, object->position);
            rotation = &object->rot[2];
            vec_scale_to_length(local, local, state->walk_speed * PAL_SPEED(PER_SEC(1)));
            heading = fast_arc_tan(state->point[0] - object->position[0],
                                    state->point[1] - object->position[1]);
            math_approach_target_with_direction_mode(rotation, (float *)&state->move.turn_velocity, 0, heading, state->move.turn_accel,
                          state->move.turn_braking, state->move.max_turn_speed);
            hero_set_control_motion_and_step(object, local);
            return;
        }
        if (object->state == PROTOPET_MULTIPLIES) return;
        if (state->is_running != 0) moby_step_at_own_position_factor_pal((unsigned char *)object, state->step_speed);
        else moby_step_at_own_position_pal(object);
        return;
    case 5: {
        float phase = moby_get_anim_value(object);
        if (phase > 10.0f && phase < 17.0f && ((u32)state->move.result & 15) == 0 &&
            state->move.blocked_frames == 0 && state->move.air_frames == 0) {
            FastVecScale(local, object->rot_rows, 10.0f);
            FastVecAdd(local, object->position, local);
            moby_turn_toward_target_l01_pal(object, (char *)local);
            if (!(state->move.ground_height <= object->position[2])) return;
            if (state->move.velocity[2] > 0.004f) state->move.velocity[2] = 0.004f;
            return;
        }
        if (state->is_running != 0) moby_step_at_own_position_factor_pal((unsigned char *)object, state->step_speed);
        else moby_step_at_own_position_pal(object);
        return;
    }
    case 4:
        moby_turn_toward_target_and_step_pal(object, state->point, state->turn_speed);
        if (object->position[2] >= state->move.ground_height && state->move.velocity[2] > 0.004f)
            state->move.velocity[2] = 0.004f;
        if ((unsigned int)(object->state - 11) > 1) return;
        if (state->move.blocked_frames < 16) return;
        if (state->move.velocity[2] < 0.001f && (s32)state->move.wall_moby == 0)
            moby_set_state((unsigned char *)object, PROTOPET_TURNS, -1);
        return;
    case 9: {
        char *velocity;
        char *position;
        if (object->state == PROTOPET_WAITS_FOR_LAUNCH) return;
        scale = state->move.radius;
        local[0] = *(VecQuad *)state->move.velocity;
        if (state->can_hop == 0) {
            state->move.flags |= 2;
            state->move.radius = (scale * object->scale) / state->full_scale;
        } else {
            state->move.radius = (scale * object->scale) / state->full_scale;
        }
        velocity = ((char *)state->move.velocity);
        hero_set_control_motion_and_step(object, velocity);
        state->move.radius = scale;
        if (vector_length_sq(state->move.last_step) > 0.0f && (s32)state->move.wall_moby == 0) {
            state->bite_count++;
            position = object->position;
            FastVecAdd(position, position, state->move.last_step);
            reflect_vector(velocity, local, &g_collision_hit_l18.normal.q);
            FastVecScale(velocity, velocity, 0.8f);
            FastVecAdd(position, position, velocity);
        }
        state->move.velocity[2] -= state->move.gravity;
        return;
    }
    case 13:
        if (object->state != PROTOPET_IS_THROWN) return;
        state->move.velocity[2] -= state->move.gravity;
        hero_set_control_motion_and_step(object, state->move.velocity);
        return;
    }
}
