#include "common.h"
#include "structs/moby.h"
#include "pvars/homing_bomb.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
extern float g_bomb_rate __attribute__((sda));
extern float g_bomb_elapsed_param __attribute__((sda));
/* The incoming second pointer is live at the first vector subtraction. */
/* Moves the homing bomb toward a target point with smooth speed changes and turns it to face the way it moves. */
void homing_bomb_move_to_target(Moby *self, float *target)
{
    Vec4 offset, velocity, delta, angles, rotationInput;
    float matrix[12] __attribute__((aligned(16)));
    HomingBombVars *state;
    u8 *movement;
    u8 *position = self->position;
    float rate, elapsed;
    state = self->pvars;
    FastVecSub(&offset, target, position);
    rate = g_bomb_rate * (1.0f / 3600.0f);
    elapsed = g_bomb_elapsed_param * (1.0f / 60.0f);
    movement = (u8 *)state + 0x50;
    offset.f[2] = 0.0f;
    math_step_value_toward_target(&self->position[2], (float *)((u8 *)state + 0x5C), state->rest_yaw, rate, rate, elapsed);
    vec_scale_to_length(&velocity, &offset, elapsed);
    rotationInput.q = 0;
    rotationInput.f[2] = state->turn_speed;
    angles.q = (VecQuad)rotationInput.q;
    euler_rotation_basis(matrix, &angles);
    matrix_mul_vec3(&velocity, &velocity, matrix);
    FastVecSub(&delta, &velocity, movement);
    vec_clamp_length(delta.f, rate);
    FastVecAdd(movement, movement, &delta);
    FastVecAdd(position, position, movement);
}
