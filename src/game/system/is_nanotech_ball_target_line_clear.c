#include "include_asm.h"
#include "names.h"

/* func_00313678 - 84 bytes, 28 places.  qcopy needs the copy source kept in a
 * char * local while the call passes the same pointer; folding the load made
 * the source address a constant offset.  Matches in all three releases. */

typedef int TI128 __attribute__((mode(TI)));

extern void gravity_offset_position(void *p, float *a1, float *a2, float f);
extern int CollLine(void *a, void *b, int mode, void *self, int flag);
extern char g_hero_target_point[];

/* Checks that nothing blocks the line from a nanotech ball to its target. Returns 1 when the way is clear. */
int is_nanotech_ball_target_line_clear(char *ball)
{
    char start_point[16];
    char *position = ball + 0x10;

    *(TI128 *)start_point = *(TI128 *)position;
    gravity_offset_position(position, (float *)start_point, (float *)start_point, -0.5f);
    return CollLine(start_point, g_hero_target_point, 0x12, 0, 0) == 0;
}

/* func_00314E28: the distance test passes target and origin straight through from $a0/$a1. */
extern float fast_vec_dist(float *, float *);
extern void FastVecSub(float *, float *, float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);
extern float vec_distance_xy(float *, float *);
extern float mat_fast_helper_a(float, float);
extern float square_root(float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);

/* Writes the velocity that throws an item from start to destination, never aiming farther than
   limit. gravity is per frame squared, and throws shorter than min_range are treated as that
   long. */
void moby_compute_throw_velocity(float *start, float *destination, float *velocity, float gravity, float min_range, float limit) {
    float end_point[4] __attribute__((aligned(16)));
    float max_speed_squared = gravity * limit * 0.5f;
    float range;
    float rise;
    float yaw;
    float speed;
    float speed_squared;

    if (limit < fast_vec_dist(start, destination)) {
        FastVecSub(end_point, destination, start);
        vec_scale_to_length(end_point, end_point, limit - 0.01f);
        FastVecAdd(end_point, end_point, start);
    } else {
        *(TI128 *)end_point = *(TI128 *)destination;
    }
    range = vec_distance_xy(start, end_point);
    rise = end_point[2] - start[2];
    yaw = mat_fast_helper_a(end_point[0] - start[0], end_point[1] - start[1]);
    if (range < min_range) {
        range = min_range;
    }
    if (range <= rise) {
        rise = range - 0.01f;
    }
    speed_squared = gravity * range * range / (2.0f * (range - rise));
    if (max_speed_squared < speed_squared) {
        speed_squared = max_speed_squared;
    }
    speed = square_root(speed_squared);
    velocity[0] = math_fast_sin_or_cos_a(yaw) * speed;
    velocity[1] = math_fast_sin_or_cos_b(yaw) * speed;
    velocity[2] = speed;
}
