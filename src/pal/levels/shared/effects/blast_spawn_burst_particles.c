#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/moby.h"
#include "globals/blast_burst_colors_a.h"
#include "globals/blast_burst_light.h"
#include "pal_frames.h"

extern CameraSystem g_camera_l00 __attribute__((nosda));
extern BlastBurstColorsA g_blast_burst_colors_a __attribute__((nosda));
extern BlastBurstColorsA g_blast_burst_colors_b __attribute__((nosda));
extern BlastBurstLight g_blast_burst_light __attribute__((nosda));
extern char *part_spawn_firework_spark(void *, void *, unsigned int, unsigned int, int, int, int, int, float, float);
extern char *part_spawn_spark(void *, void *, int, int, int, int, int, int, int, float);

/* Starts a big burst at the position: it throws out sparks, trails and smoke with random speeds and colours, and adds a bright flash of light (PAL: 50 Hz). */
void blast_spawn_burst_particles_pal(Moby *object, Vec4 *position) {
    Vec4 delta, velocity, random;
    /* Both 24-byte local copies begin on observed 16-byte stack boundaries. */
    BlastBurstColorsA colorsA __attribute__((aligned(16)));
    BlastBurstColorsA colorsB __attribute__((aligned(16)));
    char *base;
    char *base2;
    Vec4 *vp;
    float distance, pitch, yaw, speed, rate;
    int i, j, k, a, b, lifetimeA, lifetimeB;
    int colorA, colorB;
    unsigned int *pa, *pb;
    rate = PAL_SPEED(PER_SEC(1));
    base = object->rot_rows;
    FastVecSub(&delta, g_camera_l00.pos, position);
    distance = FastVecLength(&delta);
    random.q = 0;
    random.f[0] = math_random_float_range(-1.0f, 1.0f);
    random.f[1] = math_random_float_range(-1.0f, 1.0f);
    random.f[2] = math_random_float_range(-1.0f, 1.0f);
    delta.f[2] += distance * 0.5f;
    velocity.q = (VecQuad)random.q;
    vec_scale_to_length(&velocity, &velocity, distance * 0.004f);
    vec_scale_to_length(&delta, &delta, (distance + distance) * rate);
    FastVecAdd(&velocity, &velocity, &delta);
    clamp_vector_length(&velocity, &velocity, PAL_SPEED(PER_SEC(10)));
    matrix_mul_vec3(&velocity, &velocity, base);
    lifetimeA = math_random_int_range(PAL_FRAMES(60), PAL_FRAMES(90));
    part_spawn_spinning_debris(position, &velocity, lifetimeA, 0, 0);
    i = 8;
    do {
        i--;
        pitch = math_random_float_range(DEG(25), DEG(45));
        yaw = math_random_angle();
        speed = math_random_float_range(13.0f, 20.0f);
        vec_build_spherical_offset(random.f, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        matrix_mul_vec3(&random, &random, object->rot_rows[0]);
        lifetimeA = math_random_int_range(50, 75);
        part_spawn_spinning_debris(position, &random, lifetimeA, 1, 0);
    } while (i >= 0);
    vp = &velocity;
    vec_clear_128(&vp->q);
    j = 9;
    do {
        j--;
        speed = math_random_float_range(8.0f, 10.0f) * PAL_SPEED(PER_SEC(1));
        colorsA = g_blast_burst_colors_a;
        colorsB = g_blast_burst_colors_b;
        pa = &colorsA.values[math_random_int_below(6)];
        pb = &colorsB.values[math_random_int_below(6)];
        lifetimeA = math_random_int_range(17, 33);
        lifetimeB = math_random_int_range(42, 58);
        part_spawn_firework_spark(position, vp, *pa, *pb, lifetimeA, lifetimeB, 0, 0,
                     600000.0f, speed * 1.5f);
    } while (j >= 0);
    g_blast_burst_light.color_r = g_blast_burst_light.color_b = g_blast_burst_light.color_g = 40.0f;
    moby_spawn_template_effect(&g_blast_burst_light, position, 0, 0);
    base2 = object->rot_rows;
    k = 49;
    do {
        k--;
        pitch = math_random_float_range(DEG(8), DEG(35));
        yaw = math_random_angle();
        speed = math_random_float_range(16.0f, 30.0f);
        vec_build_spherical_offset(random.f, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        colorA = gfx_swap_packed_color_channels(0x4F007FFF, 0);
        colorB = gfx_swap_packed_color_channels(0x1F00007F, 0);
        matrix_mul_vec3(&random, &random, base2);
        lifetimeA = math_random_int_range(50, 100);
        part_spawn_spark(position, &random, colorA, colorB, lifetimeA - 10, 1, -1, -1, 0, 40000.0f);
    } while (k >= 0);
}
