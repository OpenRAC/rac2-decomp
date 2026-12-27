#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pvars/camera_trigger_area.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"

/* The camera's 128-byte matrices, reloaded through an absolute macro access each time. */
extern Cuboid *g_cuboids_l03[] __attribute__((sda));
extern CameraSystem g_camera_l03;


/* Works out where the moby should aim and which angles it needs to face a target seen through the camera. */
void cam_compute_aim_and_angles(Moby *self, f32 *aim, f32 *angles)
{
    f32 rel[4] __attribute__((aligned(16)));
    f32 tilt[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    CameraTriggerAreaVars *state = self->pvars;
    f32 near;
    f32 x;

    FastVecSub(rel, g_hero.motion.pos, g_cuboids_l03[0][state->cuboid].position);
    matrix_mul_vec3(rel, rel, g_cuboids_l03[0][state->cuboid].inverse[0]);
    near = 0.5f - vec_distance_xy(g_hero.motion.pos, g_camera_l03.pos) * 0.0625f;
    if (near < 0.0f)
        near = 0.0f;
    x = rel[0] - near;
    if (1.0f < x)
        x = 1.0f;
    else if (x < -1.0f)
        x = -1.0f;
    *(VecQuad *)tilt = 0;
    tilt[0] = x;
    tilt[3] = 1.0f;
    transform_vector(aim, tilt, &g_cuboids_l03[0][state->cuboid]);
    vec_clear_128(angles);
    qcopy(rel, g_hero.motion.pos);
    rel[2] = self->position[2];
    FastVecSub(dir, rel, aim);
    dir[2] += 2.0f;
    angles[1] = -fast_arc_tan(vec_length_xy(dir), dir[2]);
    angles[2] = fast_arc_tan(dir[0], dir[1]);
}
