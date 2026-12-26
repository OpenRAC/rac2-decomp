#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern float fast_vec_dist(void *, void *);
extern int find_nearest_path_point(int, TI128 *, TI128 *, float, float, float, int *, float *, int);
extern short path_step_along_entry(char *, int, TI128 *, int, int, float);
extern int path_move_moby_turn_speed(char *, TI128 *, float);
extern int g_path_l09_table[];

/* Finds the closest point on a level table path and steps the object toward the nearer neighbor along it. */
int path_steer_moby_to_nearest(Moby *moby, int path_index)
{
    char *vars = moby->pvars;
    struct { TI128 v0, v1, v2, v3; int e; float f; } points;
    TI128 *search_position = (TI128 *)(vars + 0x140);

    points.e = -1;
    find_nearest_path_point(g_path_l09_table[path_index], search_position, &points.v0, 100000.0f, 1.0f, points.f = 0.0f, &points.e, &points.f, 0);
    if (fast_vec_dist(&points.v0, (TI128 *)moby->position) > 2.0f) {
        TI128 *ahead_point = &points.v2;
        short forward_index = path_step_along_entry(moby, path_index, ahead_point, *(short *)(vars + 0x118), 1, *(float *)(vars + 0x78) * 10.0f);
        TI128 *behind_point = &points.v3;
        short back_index = path_step_along_entry(moby, path_index, behind_point, *(short *)(vars + 0x118), -1, *(float *)(vars + 0x78) * 10.0f);
        float ahead_distance;

        fast_vec_dist(search_position, ahead_point);
        fast_vec_dist(search_position, behind_point);
        ahead_distance = fast_vec_dist(&points.v0, ahead_point);
        if (ahead_distance < fast_vec_dist(&points.v0, behind_point)) {
            points.v1 = *ahead_point;
            *(short *)(vars + 0x118) = forward_index;
        } else {
            points.v1 = *behind_point;
            *(short *)(vars + 0x118) = back_index;
        }
    } else {
        points.v1 = points.v0;
    }
    {
        float distance = fast_vec_dist(moby->position, &points.v0);
        return path_move_moby_turn_speed(moby, &points.v1, distance);
    }
}
