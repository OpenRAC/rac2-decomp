#include "common.h"
#include "pvars/hover_tank.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float fast_vec_dist(void *, void *);
extern int find_nearest_path_point(int, VecQuad *, VecQuad *, float, float, float, int *, float *, int);
extern short path_step_along_entry(char *, int, VecQuad *, int, int, float);
extern int path_move_moby_turn_speed(char *, VecQuad *, float);
extern int g_path_l09_table[];

/* Finds the closest point on a level table path and steps the object toward the nearer neighbor along it. */
int path_steer_moby_to_nearest(Moby *moby, int path_index)
{
    HoverTankVars *vars = moby->pvars;
    struct { VecQuad v0, v1, v2, v3; int e; float f; } points;
    VecQuad *search_position = (VecQuad *)vars->aim.position;

    points.e = -1;
    find_nearest_path_point(g_path_l09_table[path_index], search_position, &points.v0, 100000.0f, 1.0f, points.f = 0.0f, &points.e, &points.f, 0);
    if (fast_vec_dist(&points.v0, (VecQuad *)moby->position) > 2.0f) {
        VecQuad *ahead_point = &points.v2;
        short forward_index = path_step_along_entry(moby, path_index, ahead_point, vars->move.path_point, 1, vars->move.max_speed * 10.0f);
        VecQuad *behind_point = &points.v3;
        short back_index = path_step_along_entry(moby, path_index, behind_point, vars->move.path_point, -1, vars->move.max_speed * 10.0f);
        float ahead_distance;

        fast_vec_dist(search_position, ahead_point);
        fast_vec_dist(search_position, behind_point);
        ahead_distance = fast_vec_dist(&points.v0, ahead_point);
        if (ahead_distance < fast_vec_dist(&points.v0, behind_point)) {
            points.v1 = *ahead_point;
            vars->move.path_point = forward_index;
        } else {
            points.v1 = *behind_point;
            vars->move.path_point = back_index;
        }
    } else {
        points.v1 = points.v0;
    }
    {
        float distance = fast_vec_dist(moby->position, &points.v0);
        return path_move_moby_turn_speed(moby, &points.v1, distance);
    }
}
