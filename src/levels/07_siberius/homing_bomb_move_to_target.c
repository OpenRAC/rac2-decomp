#include "common.h"
#include "structs/moby.h"
#include "pvars/homing_bomb.h"
typedef int SibQuad __attribute__((mode(TI)));
typedef union { SibQuad quad; float value[4]; } SibVector;
extern float g_bomb_rate __attribute__((sda));
extern float g_bomb_elapsed_param __attribute__((sda));
extern void FastVecSub(void *, void *, void *);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_clamp_length(float *, float);
extern void FastVecAdd(void *, void *, void *);
/* The incoming second pointer is live at the first vector subtraction. */
/* Moves the homing bomb toward a target point with smooth speed changes and turns it to face the way it moves. */
void homing_bomb_move_to_target(Moby *self, float *target)
{
    SibVector offset, velocity, delta, angles, rotationInput;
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
    offset.value[2] = 0.0f;
    math_step_value_toward_target(&self->position[2], (float *)((u8 *)state + 0x5C), state->rest_yaw, rate, rate, elapsed);
    vec_scale_to_length(&velocity, &offset, elapsed);
    rotationInput.quad = 0;
    rotationInput.value[2] = state->unk_64;
    angles.quad = rotationInput.quad;
    euler_rotation_basis(matrix, &angles);
    matrix_mul_vec3(&velocity, &velocity, matrix);
    FastVecSub(&delta, &velocity, movement);
    vec_clamp_length(delta.value, rate);
    FastVecAdd(movement, movement, &delta);
    FastVecAdd(position, position, movement);
}
