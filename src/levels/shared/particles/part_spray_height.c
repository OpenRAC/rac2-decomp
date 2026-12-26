#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/barrier_pieces.h"

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Quad __attribute__((aligned(16)));

/* The parts of the moby's own data that this file reads. */
typedef struct {
    u8 unk_00[0xA0];
    /* 0xA0 */ f32 height;
} SprayVars;

extern f32 g_camera_l22_position[];
extern s32 g_spray_max_count_base;
extern f32 g_spray_count_scale __attribute__((sda));
extern f32 g_spray_max_count_scale __attribute__((sda));
extern Moby *bouncing_debris_create(Moby *moby, void *position, void *rotation);

/* Throws pieces of debris from random places along a moby's height. There are more of them, and further apart, when the
   hero is near. */
void part_spray_height(Moby *moby)
{
    BarrierPiecesVars *vars = moby->pvars;
    f32 nearness = 60.0f / fast_vec_dist(g_camera_l22_position, moby->position);
    f32 count;
    f32 step_size;
    f32 max_count;
    f32 height;
    s32 i;
    Quad position, scratch, rotation;

    if (nearness > 2.2f) {
        nearness = 2.7f;
    }
    height = vars->height;
    count = nearness * nearness * height * g_spray_count_scale;
    max_count = (f32)g_spray_max_count_base * g_spray_max_count_scale;
    step_size = height / count;
    if (count > max_count) {
        count = max_count;
    }
    for (i = 0; (f32)i < count; i++) {
        f32 up = IntToFloat(i) * step_size;
        f32 spread = nearness + up * 0.1f;

        scratch.q = 0;
        scratch.f[0] = math_random_signed_float_range(0.0f, spread);
        scratch.f[1] = math_random_signed_float_range(0.0f, spread);
        scratch.f[2] = up;
        position.q = scratch.q;
        matrix_mul_vec3(&position, &position, moby->rot_rows);
        FastVecAdd(&position, &position, moby->position);
        rotation.q = 0;
        rotation.f[0] = math_random_angle();
        rotation.f[1] = math_random_angle();
        rotation.f[2] = math_random_angle();
        scratch.q = rotation.q;
        bouncing_debris_create(moby, &position, &scratch);
    }
}
