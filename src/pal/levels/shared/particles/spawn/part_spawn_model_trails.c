#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

/* part_spawn_model_trails_pal, the PAL copy of part_spawn_model_trails: the same C, where wrap *(const int *)(info + 8) PAL_FRAMES({e}); lit 10 becomes 8; rewrap math_random_int_range(D_L00_001B0690_gp, g_trail_duration_max). */
#include "structs/vector.h"

typedef float TrailVector[4] __attribute__((aligned(16)));
extern int coll_scatter_points_in_shapes(float, char *, int, Vec4f *, int);
extern float g_unused_trail_float_gp SDATA(D_L00_001B0660);
extern int g_unused_trail_int_gp SDATA(D_L00_001B0664);
extern float g_trail_size_min_gp SDATA(D_L00_001B0668);
extern float g_trail_l00_speed_min_gp SDATA(D_L00_001B0670);
extern float g_trail_from_height_min_gp SDATA(D_L00_001B0680);
extern int g_trail_duration_min_gp SDATA(D_L00_001B0690);
extern float g_trail_size_max __attribute__((sda));
extern float g_trail_speed_max_l00 __attribute__((sda));
extern float g_trail_speed_alt_min NOT_SDA;
extern float g_trail_speed_alt_max __attribute__((sda));
extern float g_trail_from_height_max __attribute__((sda));
extern float g_trail_to_height_min __attribute__((sda));
extern float g_trail_to_height_max __attribute__((sda));
extern int g_trail_duration_max __attribute__((sda));

/* The sampler clamps n to its limit and writes only output[0..n-1]. The
 * constructor consumes all four floats from each endpoint, including size w.
 * Sampled position w is not guaranteed initialized: the constructor transfers
 * it, but the family-2 update adds XYZ only and the normal renderer replaces
 * the output w with zero before consumption. No extra initialization is added.
 * Retail performs the initial zero-z and randomized-w stores before later
 * overwrites; its RNG calls and actual writes are retained without qualifiers.
 * The second radial lower bound is absolute, including at the RNG call site:
 * NOT_SDA plus the standard no-split-addresses profile retains that access. */
void part_spawn_model_trails_pal(unsigned char *object, const unsigned char *info, float opacity)
{
    Vec4f points[32] __attribute__((aligned(16)));
    TrailVector start_velocity, end_velocity;
    const HitReaction *model;
    float angle, speed, size;
    u32 original;
    int count, i, color, end_color, duration;
    model = (const unsigned char *)moby_get_hit_reaction(object);
    if ((unsigned char *)model == 0)
        return;
    count = coll_scatter_points_in_shapes(g_unused_trail_float_gp, object, 32, points, model->burn_particles);
    for (i = 0; i < count; i++) {
        angle = math_random_angle();
        speed = math_random_float_range(g_trail_l00_speed_min_gp, g_trail_speed_max_l00) * 0.020000001f;
        start_velocity[0] = FastCos(angle) * speed;
        start_velocity[1] = FastSin(angle) * speed;
        /* KEPT: the 0 and the two random sizes below are stored and then replaced, as in retail. */
        start_velocity[2] = 0.0f;
        start_velocity[2] = math_random_float_range(g_trail_from_height_min_gp, g_trail_from_height_max) * 0.020000001f;
        start_velocity[3] = math_random_float_range(0.1f, 0.2f);
        angle = FastAddRotations(angle, math_random_float_range(120.0f, 240.0f) * 0.017453294f);
        speed = math_random_float_range(g_trail_speed_alt_min, g_trail_speed_alt_max) * 0.020000001f;
        end_velocity[0] = FastCos(angle) * speed;
        end_velocity[1] = FastSin(angle) * speed;
        end_velocity[2] = 0.0f;
        end_velocity[2] = math_random_float_range(g_trail_to_height_min, g_trail_to_height_max) * 0.020000001f;
        end_velocity[3] = math_random_float_range(0.1f, 0.2f);
        size = math_random_float_range(g_trail_size_min_gp, g_trail_size_max);
        end_velocity[3] = start_velocity[3] = size;
        original = *(const u32 *)info;
        color = (int)FastTweenColor((original & 0xFFFFFF) | 0x10000000, original, opacity);
        end_color = *(const int *)(info + 8);
        duration = PAL_FRAMES(math_random_int_range(g_trail_duration_min_gp, g_trail_duration_max));
        part_spawn_trail(&points[i], start_velocity, end_velocity, color, end_color, 4, duration, 8, g_unused_trail_int_gp);
    }
}
