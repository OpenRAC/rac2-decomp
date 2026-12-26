#include "names.h"
/* func_L02_003D52A8 in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections -g). */
#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

extern float g_chainblade_ground_height;
extern float fast_vec_dist(void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);


/* Moves the Chainblade into throwing position above the hero. Returns 0 if the spot is too high, 1 while moving and 2 once it has arrived. */
int chainblade_move_to_throw_position(Moby *self) {
    float goal_position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float *goal = goal_position;
    ChainbladeVars *state = self->pvars;
    float angle = 1.15f;
    float distance;
    float height;
    float sine;
    float cosine;
    *(VecQuad *)goal_position = *(VecQuad *)self->position;
    distance = fast_vec_dist(goal_position, ((char *)state->unk_30C) + 0x10);
    sine = FastCos(angle);
    cosine = FastSin(angle);
    height = g_chainblade_ground_height + distance * sine / cosine;
    goal[2] = height - 4.2f;
    if (g_chainblade_ground_height + 5.0f < goal[2])
        return 0;
    if (goal[2] < g_chainblade_ground_height + 0.5f) {
        float scale = 4.7f / (goal[2] - g_chainblade_ground_height + 4.2f);
        FastVecSub(delta, self->position, ((char *)state->unk_30C) + 0x10);
        delta[2] = 0.0f;
        FastVecScale(delta, delta, scale);
        FastVecAdd(&goal_position, &goal_position, delta);
        math_step_value_toward_target(self->position, state->move.velocity, goal[0], 0.025f, 0.025f, 2.5000002f);
        math_step_value_toward_target(&self->position[1], &state->move.velocity[1], goal[1], 0.025f, 0.025f, 2.5000002f);
        math_approach_target_with_direction_mode(&self->rot[2], fast_arc_tan(*(float *)(((char *)state->unk_30C) + 0x10) - self->position[0],
                         *(float *)(((char *)state->unk_30C) + 0x14) - self->position[1]), 0.003490659f, 0.003490659f, 0.22107507f, &state->move.turn_velocity, 0);
    } else {
        math_step_value_toward_target(&self->position[2], (s32 *)&state->move.velocity[2], goal[2], 0.025f, 0.025f, 2.5000002f);
        math_approach_target_with_direction_mode(&self->rot[2], fast_arc_tan(*(float *)(((char *)state->unk_30C) + 0x10) - self->position[0],
                         *(float *)(((char *)state->unk_30C) + 0x14) - self->position[1]), 0.003490659f, 0.003490659f, 0.22107507f, &state->move.turn_velocity, 0);
    }
    if (fast_vec_dist(self->position, &goal_position) < 0.0001f) {
        *(s32 *)&state->move.velocity[2] = 0;
        return 2;
    }
    return 1;
}
