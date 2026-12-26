#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"


extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern float math_approach_target_with_direction_mode(char *, char *, float, float, float, float, int);
extern void math_update_wrapped_angle_offset(char *, char *, char *, float, float, float);

/* Steers the Chainblade smoothly towards a goal position, a heading and a tilt. */
void chainblade_steer_toward_pal(Moby *self, VecQuad *goal, float heading, float tilt) {
    ChainbladeVars *state = self->pvars;
    VecQuad vec = *goal;
    float *v = (float *)&vec;

    math_step_value_toward_target(self->position, state->move.velocity, v[0], 0.036000002f, 0.036000002f, 1.8000001f);
    math_step_value_toward_target(&self->position[1], &state->move.velocity[1], v[1], 0.036000002f, 0.036000002f, 1.8000001f);
    math_step_value_toward_target(&self->position[2], (s32 *)&state->move.velocity[2], v[2], 0.036000002f, 0.036000002f, 1.8000001f);
    math_approach_target_with_direction_mode(&self->rot[2], &state->move.turn_velocity, heading, 0.005026549f, 0.005026549f,
                0.26529008f, 0);
    math_approach_target_with_direction_mode(&self->rot[1], &state->pitch_velocity, tilt, state->move.turn_accel,
                state->move.turn_braking, state->move.max_turn_speed, 0);
    math_update_wrapped_angle_offset(self, &state->random_angle, &state->orbit_speed, 0.5f, 0.10471977f, -1.0f);
}

