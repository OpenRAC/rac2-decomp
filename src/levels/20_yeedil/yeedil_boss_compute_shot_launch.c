#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


typedef union {
    VecQuad v;
    struct { f32 x, y, z, w; } f;
} YeedilBossComputeShotVec;


/* Works out where the enemy fires from and how fast and in which direction the shot flies, with a bit of randomness. */
void yeedil_boss_compute_shot_launch(Moby *moby, char *out_position, char *out_velocity, float *aim_angle) {
    YeedilBossVars *state = moby->pvars;
    YeedilBossComputeShotVec muzzle;
    YeedilBossComputeShotVec throw_base;
    YeedilBossComputeShotVec scratch;
    struct {
        VecQuad angles;
        YeedilBossComputeShotVec adjustment;
        VecQuad basis[3];
    } transform;
    f32 random_value;

    muzzle.v = 0;
    muzzle.f.x = 5.0f;
    scratch.v = 0;
    muzzle.f.z = 5.5f;
    random_value = math_random_float_range(-1.0f, 1.0f);
    scratch.f.y = random_value;
    transform.adjustment.v = 0;
    throw_base.v = scratch.v;
    transform.adjustment.f.z = state->joint0_turn.rot[2] * 0.5f;
    transform.angles = transform.adjustment.v;
    euler_rotation_basis(transform.basis, &transform.angles);
    multiply_matrix3x3(transform.basis, transform.basis, moby->rot_rows);
    FastVecAdd((char *)&muzzle, (char *)&muzzle, (char *)&throw_base);
    matrix_mul_vec3((char *)&muzzle, (char *)&muzzle, (char *)&transform.basis);
    FastVecAdd(out_position, (char *)&muzzle, moby->position);
    random_value = math_random_float_range(5.0f, 10.0f);
    throw_base.f.x = random_value;
    random_value = math_random_float_range(4.0f, 6.0f);
    throw_base.f.z = random_value;
    matrix_mul_vec3((char *)&scratch, (char *)&throw_base, (char *)&transform.basis);
    FastVecScale(out_velocity, (char *)&scratch, PER_SEC(1));
    *aim_angle = *aim_angle * throw_base.f.y;
}
