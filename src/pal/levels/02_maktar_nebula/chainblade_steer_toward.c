#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"


extern float math_approach_target_with_direction_mode(char *, char *, float, float, float, float, int);

/* Steers the Chainblade smoothly towards a goal position, a heading and a tilt. */
void chainblade_steer_toward_pal(Moby *self, VecQuad *goal, float heading, float tilt) {
    ChainbladeVars *state = self->pvars;
    VecQuad vec = *goal;
    float *v = (float *)&vec;

    math_step_value_toward_target(self->position, state->move.velocity, v[0], PAL_ACCEL(0.025f), PAL_ACCEL(0.025f), 1.8000001f);
    math_step_value_toward_target(&self->position[1], &state->move.velocity[1], v[1], PAL_ACCEL(0.025f), PAL_ACCEL(0.025f), 1.8000001f);
    math_step_value_toward_target(&self->position[2], (s32 *)&state->move.velocity[2], v[2], PAL_ACCEL(0.025f), PAL_ACCEL(0.025f), 1.8000001f);
    math_approach_target_with_direction_mode(&self->rot[2], &state->move.turn_velocity, heading, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)),
                0.26529008f, 0);
    math_approach_target_with_direction_mode(&self->rot[1], &state->pitch_velocity, tilt, state->move.turn_accel,
                state->move.turn_braking, state->move.max_turn_speed, 0);
    moby_bob(self, &state->random_angle, &state->orbit_speed, 0.5f, PAL_SPEED(DEG(5)), -1.0f);
}
