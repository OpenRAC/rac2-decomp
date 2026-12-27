#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/hoverbike_racer.h"
#include "game/math.h"
#include "game/animation.h"
#include "globals/race_challenge_entry.h"

/* This body reads a small-data word through $gp. */

extern s32 g_current_map_index;
extern s32 g_hoverbike_race_index __attribute__((sda));
extern char g_linked_level_number_b[];
extern LevelPath *g_paths_l04[];
extern RaceChallengeEntry g_race_challenge_table[];
extern s32 FindNearestRoutePointIndex_any(u8 *a0, u8 *a1, s32 a2);

/* Picks a route and the nearest point on it for a racing hoverbike, then points its steering at that spot. */
void hoverbike_select_route_point(Moby *racer, EnemyHoverbikeVars *bike, s32 snap_to_point)
{
    HoverbikeRacerVars *rider_vars = bike->target->pvars;
    s32 point_index = -1;
    f32 target_dist;
    f32 point_dist;
    f32 route_length;
    u8 *route;

    if ((s32)g_linked_level_number_b == 0x28 || g_current_map_index == LEVEL_BARLOW) {
        if (rider_vars->course_path == -1) {
            bike->route = g_paths_l04[bike->path];
        } else if (g_race_challenge_table[g_hoverbike_race_index].flags & RACE_LONG_COURSE) {
            bike->route = g_paths_l04[bike->extra_branches[0]];
            if (bike->course_path == 1 && bike->course_point >= 3) {
                point_index = 0x82;
            }
        }
    }
    if (point_index == -1) {
        point_index = FindNearestRoutePointIndex_any(racer, bike->route, 1);
    }
    if (snap_to_point != 0) {
        vec_copy(racer->position, &bike->route->points[point_index]);
    }
    point_dist = IntToFloat(point_index);
    point_dist = point_dist * bike->route->points[0].w;
    if (bike->near_hero != 0) {
        target_dist = point_dist + 15.0f;
    } else {
        target_dist = point_dist + 5.0f;
    }
    bike->route_distance = target_dist;
    route = bike->route;
    route_length = *(f32 *)(route + 0x1C);
    anim_sample_key_track(target_dist, route_length, route, &bike->route_key, &bike->route_fraction, bike->route_point);
    bike->fight_frames = 0;
    rider_vars->turn_scale = 1.0f;
    rider_vars->rival = 0;
}

/* A route of g_paths_l04: a point count, then the points. */
typedef struct {
    int count;                  /* 0x00 */
    u8 pad04[0x10 - 0x04];
    float points[1][4];         /* 0x10: count points */
} Route;


extern char g_linked_level_number_a[];     /* an absolute symbol: 4 in level 04 */

/* Returns the index of the point of path nearest to the moby: a coarse pass over every
   fifth point, then a pass over the ten points around the best one, wrapping at the ends.
   With clamp set, in Barlow (level 4) and Joba (level 11), an index inside certain
   stretches of the moby's routes is moved to the end of the frame. */
int FindNearestRoutePointIndex(Moby *moby, Route *path, int clamp)
{
    int best = 0;
    int i;
    int index;
    int count;
    int offset;
    float nearest = 99999.0f;
    float distance;
    float delta[4];

    for (i = 0; i < path->count; i += 5) {
        FastVecSub(delta, moby->position, path->points[i]);
        distance = vector_length_sq(delta);
        if (distance < nearest) {
            nearest = distance;
            best = i;
        }
    }

    count = path->count;
    for (offset = -5; offset < 5; offset++) {
        index = best + offset;
        if (index < 0)
            index += count;
        else if (index >= count)
            index -= count;
        FastVecSub(delta, moby->position, path->points[index]);
        distance = vector_length_sq(delta);
        if (distance < nearest) {
            best = index;
            nearest = distance;
        }
    }

    if (clamp) {
        if ((int)g_linked_level_number_a == 40 || g_current_map_index == LEVEL_BARLOW) {
            LevelPath *route6;

            if (moby->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                HoverbikeRacerVars *vars = moby->pvars;
                route6 = g_paths_l04[vars->extra_routes[0]];
            } else {
                EnemyHoverbikeVars *vars = moby->pvars;
                route6 = g_paths_l04[vars->extra_branches[0]];
            }
            if (path == route6 && best >= 105 && best < 124)
                best = 124;
        } else if (g_current_map_index == LEVEL_JOBA) {
            LevelPath *route0;
            LevelPath *route7;
            LevelPath *route2;

            if (moby->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                HoverbikeRacerVars *vars = moby->pvars;
                route7 = g_paths_l04[vars->extra_routes[1]];
                route0 = g_paths_l04[vars->routes[0]];
                route2 = g_paths_l04[vars->routes[2]];
            } else {
                EnemyHoverbikeVars *vars = moby->pvars;
                route7 = g_paths_l04[vars->extra_branches[1]];
                route0 = g_paths_l04[vars->path];
                route2 = g_paths_l04[vars->branches[1]];
            }
            if (path == route7) {
                if (best >= 12 && best < 22)
                    best = 22;
                else if (best >= 59 && best < 71)
                    best = 71;
            } else if (path == route0) {
                if (best >= 183 && best < 203)
                    best = 203;
                else if (best >= 55 && best < 62)
                    best = 62;
            } else if (path == route2) {
                if (best >= 4 && best < 9)
                    best = 9;
            }
        }
    }
    return best;
}
