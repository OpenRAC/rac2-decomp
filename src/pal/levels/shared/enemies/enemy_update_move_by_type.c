#include "names.h"
/* func_PAL_L18_003FAD60, the PAL copy of func_L18_003F6CA8: the same C, where rename func_L01_00321178 becomes func_PAL_L01_00323068; rename func_002B5278 becomes func_PAL_002B5E30; rename func_002B5258 becomes func_PAL_002B5E10; rename func_002B4FF0 becomes func_PAL_002B5BA8. */
/* func_PAL_L18_003FAD60 from L18_002C4000.c: dispatches on the object's byte at +0x42.
 * Its own unit: the velocity snapshot needs -frac2-qcopy -frac2-qcopy-barrier, and the
 * selector switch's jump table is this unit's only .rodata.
 */
#include "common.h"
#include "pvars/protopet.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float moby_get_anim_value(char *);
extern int hero_set_control_motion_and_step(char *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float math_approach_target_with_direction_mode(float *, float *, int, float, float, float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern int moby_step_at_own_position_factor_pal(unsigned char *, float);
extern int moby_step_at_own_position_pal(char *);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern void moby_set_state(unsigned char *, int, int);
extern float func_L00_002EE290(void *);
extern void reflect_vector(void *, void *, void *);
extern VecQuad g_normalize_scratch_vec;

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
        if (object->state == 16 && object->seq == 2) {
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
        if (object->state == 14) {
            float *rotation;
            if (object->command == 0) return;
            FastVecSub(local, state->point, object->position);
            rotation = &object->rot[2];
            vec_scale_to_length(local, local, state->walk_speed * 0.020000001f);
            heading = fast_arc_tan(state->point[0] - object->position[0],
                                    state->point[1] - object->position[1]);
            math_approach_target_with_direction_mode(rotation, (float *)&state->move.turn_velocity, 0, heading, state->move.turn_accel,
                          state->move.turn_braking, state->move.max_turn_speed);
            hero_set_control_motion_and_step(object, local);
            return;
        }
        if (object->state == 9) return;
        if (state->is_running != 0) moby_step_at_own_position_factor_pal((unsigned char *)object, state->step_speed);
        else moby_step_at_own_position_pal(object);
        return;
    case 5: {
        float phase = moby_get_anim_value(object);
        if (phase > 10.0f && phase < 17.0f && ((u32)state->move.result & 15) == 0 &&
            state->move.blocked_frames == 0 && state->move.air_frames == 0) {
            FastVecScale(local, object->rot_rows, 10.0f);
            FastVecAdd(local, object->position, local);
            moby_l01_turn_toward_target_pal(object, (char *)local);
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
            moby_set_state((unsigned char *)object, 16, -1);
        return;
    case 9: {
        char *velocity;
        char *position;
        if (object->state == 2) return;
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
        if (func_L00_002EE290(state->move.last_step) > 0.0f && (s32)state->move.wall_moby == 0) {
            (state->bite_count)++;
            position = object->position;
            FastVecAdd(position, position, state->move.last_step);
            reflect_vector(velocity, local, &g_normalize_scratch_vec);
            FastVecScale(velocity, velocity, 0.8f);
            FastVecAdd(position, position, velocity);
        }
        state->move.velocity[2] -= state->move.gravity;
        return;
    }
    case 13:
        if (object->state != 15) return;
        state->move.velocity[2] -= state->move.gravity;
        hero_set_control_motion_and_step(object, state->move.velocity);
        return;
    }
}
