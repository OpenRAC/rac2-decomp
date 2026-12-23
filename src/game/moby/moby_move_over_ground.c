#include "common.h"

extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_length_xy(void *);
extern float mat_fast_helper_a(float, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, float, int, void *);
extern float g_collision_hit[], g_coll_hit_position[], g_coll_hit_point[];
extern float coll_get_ground_height_under_object(void *);
extern float math_fabs(float);
extern float vec_distance_xy(void *, void *);
extern void func_001290E0(void *, void *);
extern void FastVecScale(void *, void *, float);

/* Adjusts a moby's proposed new position so that it stays on the ground: refuses height changes
   over max_step, slides along walls at least max_slope steep, and (unless flag bit 1 is set)
   steps back out of anything overlapping a sphere around it. Flag bit 0 allows drops larger than
   max_step. Returns 0 if the move was blocked or altered that way, else 1, and copies the new x
   and y into old_position. */
int moby_move_over_ground(void *moby, float *old_position, float *new_position, int flags,
                  float height, float radius, float max_step, float max_slope)
{
    float delta[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    union {
        int q __attribute__((mode(TI)));
        float f[4];
    } up __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    float ground_z, push, slope_angle, probe_height;
    int line_flags = flags & 2;
    int result = 1, i;

    new_position[2] += height;
    ground_z = coll_get_ground_height_under_object(new_position);
    new_position[2] -= height;
    if (max_step < math_fabs(ground_z - old_position[2])) {
        if ((((flags ^ 1) & 1) && ground_z < old_position[2]) || old_position[2] < ground_z) {
            qcopy(new_position, old_position);
            result = 0;
        }
    }
    FastVecSub(delta, new_position, old_position);
    vec_scale_to_length(scaled, delta, radius * 1.2f);
    up.q = 0;
    up.f[2] = height;
    FastVecAdd(start, old_position, &up);
    FastVecAdd(end, start, scaled);
    if (result && CollLine(start, end, line_flags | 0x24, moby, 0)) {
        float *hit = g_collision_hit;
        if (((int *)hit)[7] > 0) {
            slope_angle = mat_fast_helper_a(hit[18], vec_length_xy(hit + 16));
            if (max_slope <= slope_angle) {
                hit[18] = 0;
                func_001290E0(hit + 16, hit + 16);
                push = (-delta[0]) * hit[16] - delta[1] * hit[17];
                if (push > 0) {
                    FastVecScale(hit + 16, hit + 16, push);
                    result = 0;
                    FastVecAdd(delta, delta, hit + 16);
                }
            }
            FastVecAdd(new_position, old_position, delta);
        }
    }
    if (!(flags & 2)) {
        float *point = g_coll_hit_position;
        float *hit = point - 8;
        probe_height = height + radius;
        i = 0;
        do {
            qcopy(probe, new_position);
            probe[2] += probe_height;
            if (!coll_test_point(probe, radius, 0x24, moby))
                break;
            slope_angle = mat_fast_helper_a(vec_distance_xy(new_position, point), hit[10] - new_position[2]);
            if (((int *)hit)[6] != 0 || max_slope < slope_angle) {
                qcopy(new_position, g_coll_hit_point);
                new_position[2] -= probe_height;
                result = 0;
            }
            i++;
        } while (i < 6);
    }
    new_position[2] += height;
    ground_z = coll_get_ground_height_under_object(new_position);
    new_position[2] -= height;
    if (max_step < math_fabs(ground_z - old_position[2])) {
        if ((((flags ^ 1) & 1) && ground_z < old_position[2]) || old_position[2] < ground_z) {
            qcopy(new_position, old_position);
            result = 0;
        }
    }
    old_position[0] = new_position[0];
    old_position[1] = new_position[1];
    return result;
}
