#include "common.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"
/* Damps an angular delta and applies its complete three-row rotation matrix.
 * AAA00 has an ignored float result; its typed EE bank interleaving preserves
 * every argument. The separate basis pointer follows its actual lifetime.
 * Native ports must reconcile the shared callee declarations consistently.
 */
#include "structs/vector.h"

extern float math_approach_target_with_direction_mode(float *, float, float *, float, float, float, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x98];
    /* 0xB4 */ f32 unk_B4;
} MobyTurnByDampedAngleState;

/* Turns the object by a damped amount toward its wanted angle and returns how much turn is left. */
float moby_turn_by_damped_angle(char *object, MobyTurnByDampedAngleState *state, VecQuad *input, char *transform) {
    /* Rotation construction writes three full rows after the local vector. */
    struct { Vec4 vector; VecQuad matrix[3]; float damping; } scratch;
    VecQuad *rot_matrix;
    char *object_basis;
    float angle_delta;
    scratch.vector.q = *input;
    angle_delta = vec_get_heading_angle(object, scratch.vector.f, transform);
    scratch.damping = 0.0f;
    math_approach_target_with_direction_mode(&scratch.damping, angle_delta, &state->unk_B4, state->unk_14, state->unk_18, PI, 0);
    qzero(&scratch.vector);
    scratch.vector.f[2] = state->unk_B4;
    rot_matrix = scratch.matrix;
    euler_rotation_basis(rot_matrix, &scratch.vector);
    object_basis = object + 0xC0;
    multiply_matrix3x3(object_basis, object_basis, rot_matrix);
    angle_delta = math_fabs(angle_delta);
    return angle_delta - math_fabs(state->unk_B4);
}
