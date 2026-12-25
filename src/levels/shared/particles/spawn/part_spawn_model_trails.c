#include "common.h"
#include "vector_math.h"

typedef struct {
    float x, y, z, w;
} ModelPoint;
typedef float TrailVector[4] __attribute__((aligned(16)));
/* Compiles only while a point is 16 bytes. */
typedef char PointExtent[sizeof(ModelPoint) == 16 ? 1 : -1];

/* What is behind moby_get_private_value_4, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x19];
    u8 shape_mask; /* where points may be placed (assumed) */
} ModelInfo;

typedef struct {
    u32 start;
    u32 unk_04;
    s32 end;
} TrailColors;

#define MAX_POINTS 32
#define PER_FRAME 0.016666668f /* 1 / 60: the speeds are in units a second */
#define TO_RADIANS 0.017453294f

extern char *moby_get_private_value_4(u8 *moby);
extern int coll_scatter_points_in_shapes(float density, char *moby, int limit, ModelPoint *out, int mask);
extern void *part_spawn_trail(void *position, float *start_velocity, float *end_velocity, int start_color,
                              int end_color, int in_frames, int mid_frames, int out_frames, int texture);
extern float D_L00_001B0660_gp SDATA(D_L00_001B0660); /* points for each unit (assumed) */
extern int D_L00_001B0664_gp SDATA(D_L00_001B0664); /* texture */
extern float D_L00_001B0668_gp SDATA(D_L00_001B0668); /* smallest size */
extern float D_L00_001B0670_gp SDATA(D_L00_001B0670); /* slowest start speed */
extern float D_L00_001B0680_gp SDATA(D_L00_001B0680); /* slowest start speed upwards */
extern int D_L00_001B0690_gp SDATA(D_L00_001B0690); /* shortest middle phase */
extern float g_trail_size_max __attribute__((sda));
extern float g_trail_l00_speed_max __attribute__((sda));
/* KEPT: NOT_SDA and -mno-split-addresses (config/cflags.txt): retail reads this one by its whole address. */
extern float g_trail_speed_alt_min NOT_SDA;
extern float g_trail_speed_alt_max __attribute__((sda));
extern float g_trail_from_height_max __attribute__((sda));
extern float g_trail_to_height_min __attribute__((sda));
extern float g_trail_to_height_max __attribute__((sda));
extern int g_trail_duration_max __attribute__((sda));

/* Spawns particles at up to 32 random points of a moby's model. Each starts off to a random side and turns 120 to 240
   degrees on its way. */
void part_spawn_model_trails(u8 *moby, const TrailColors *colors, float opacity)
{
    ModelPoint points[MAX_POINTS] __attribute__((aligned(16)));
    TrailVector start_velocity, end_velocity; /* w: the size */
    const ModelInfo *model;
    float angle, speed, size;
    u32 full_color;
    int count, i, start_color, end_color, mid_frames;

    model = (const ModelInfo *)moby_get_private_value_4(moby);
    if (model == 0) {
        return;
    }
    count = coll_scatter_points_in_shapes(D_L00_001B0660_gp, (char *)moby, MAX_POINTS, points, model->shape_mask);
    for (i = 0; i < count; i++) {
        angle = math_random_angle();
        speed = math_random_float_range(D_L00_001B0670_gp, g_trail_l00_speed_max) * PER_FRAME;
        start_velocity[0] = math_fast_sin_or_cos_a(angle) * speed;
        start_velocity[1] = math_fast_sin_or_cos_b(angle) * speed;
        /* KEPT: the 0 and the two random sizes below are stored and then replaced, as in retail. */
        start_velocity[2] = 0.0f;
        start_velocity[2] = math_random_float_range(D_L00_001B0680_gp, g_trail_from_height_max) * PER_FRAME;
        start_velocity[3] = math_random_float_range(0.1f, 0.2f);
        angle = FastAddRotations(angle, math_random_float_range(120.0f, 240.0f) * TO_RADIANS);
        speed = math_random_float_range(g_trail_speed_alt_min, g_trail_speed_alt_max) * PER_FRAME;
        end_velocity[0] = math_fast_sin_or_cos_a(angle) * speed;
        end_velocity[1] = math_fast_sin_or_cos_b(angle) * speed;
        end_velocity[2] = 0.0f;
        end_velocity[2] = math_random_float_range(g_trail_to_height_min, g_trail_to_height_max) * PER_FRAME;
        end_velocity[3] = math_random_float_range(0.1f, 0.2f);
        size = math_random_float_range(D_L00_001B0668_gp, g_trail_size_max);
        end_velocity[3] = start_velocity[3] = size;
        full_color = colors->start;
        start_color = FastTweenColor((full_color & 0xFFFFFF) | 0x10000000, full_color, opacity);
        end_color = colors->end;
        mid_frames = math_random_int_range(D_L00_001B0690_gp, g_trail_duration_max);
        part_spawn_trail(&points[i], start_velocity, end_velocity, start_color, end_color, 5, mid_frames, 10,
                         D_L00_001B0664_gp);
    }
}
