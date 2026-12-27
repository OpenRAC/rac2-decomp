#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/vehicles.h"
#include "globals/ship_path_entry.h"

/* The private data of the object, as far as this file uses it. */

typedef union F32Bits {
    float f;
    unsigned int u;
} F32Bits;

extern ShipPathEntry *g_ship_path_table[];

typedef union Path_2160 { VecQuad q; float f[4]; int count; } Path_2160;
typedef struct PathData_2160 { int count; char pad04[12]; Path_2160 points[1]; } PathData_2160;
extern void lane_store_nearest_point_as_current(void *, int);
extern void WalkPathPickNext(Moby *, int, int, float);
/* Steers the ship along its flight lanes toward a target point. It picks a lane, moves from point to point and goes around anything in the way. */
void WalkPathUpdate_pal(Moby *moby) {
    char target[16], flat[16], point[16];
    float neighbor_distances[2];
    SpaceShipVars *ship = moby->pvars;
    int path_clear, avoid_active, path_mode, next_point;
    float target_distance;
    qcopy_nc(target, ship->goal);
    qcopy_nc(flat, ship->goal);
    arena_push_point_out(flat, 0.0f);
    if (ship->goal == g_hero.motion.pos) path_clear = ship->path_is_clear;
    else path_clear = WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->goal);
    if (!path_clear && ship->lane_state == 0) ship->lane_state = 1;
    avoid_active = 1;
    if (ship->lane_state == 2) {
        if (WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->waypoint)) {
            ship->avoiding = 0; avoid_active = 0;
        }
    } else if (ship->lane_state == 4) {
        if (path_clear) { ship->avoiding = 0; avoid_active = 0; }
    } else if (ship->goal == g_hero.motion.pos && ship->path_is_clear) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (!ship->lane_state && path_clear) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (ship->lane_state == 3) {
        ship->avoiding = 0; avoid_active = 0;
    }
    if (avoid_active) {
        if (ship->avoiding && ship->move.blocked_frames < 5) {
            if (fast_vec_dist(moby->position, ship->avoid_point) < 10.0f) ship->avoiding = 0;
            qcopy(target, ship->avoid_point);
        } else {
            if (space_ship_trace_safe_point_ahead(moby)) {
                qcopy(target, ship->avoid_point);
                qcopy(ship->avoid_start, moby->position);
            }
            ship->attack_delay += 1;
        }
    }
    path_mode = ship->lane_state;
    if (path_mode != 0) {
    switch (path_mode) {
    case 1: {
        Path_2160 *lane_path;
        lane_store_nearest_point_as_current(moby, 1);
        lane_path = (Path_2160 *)g_ship_path_table[ship->lanes[ship->lane]];
        qcopy_nc(point, lane_path + (ship->lane_point + 1));
        ship->lane_state = 2;
        target_distance = fast_vec_dist(lane_path + (ship->lane_point + 1), ship->goal);
        if (ship->lane_point == 0) {
            if (fast_vec_dist(lane_path + 2, ship->goal) < target_distance) {
                ship->lane_step = 1;
                coll_project_point_on_segment(ship->waypoint, point, lane_path + (ship->lane_point + 2), moby->position);
            } else {
                vec_copy(ship->waypoint, point);
                ship->lane_step = -1;
            }
        } else if (ship->lane_point == lane_path->count - 1) {
            if (fast_vec_dist(lane_path + (lane_path->count - 1), ship->goal) < target_distance) {
                ship->lane_step = -1;
                coll_project_point_on_segment(ship->waypoint, point, lane_path + ship->lane_point, moby->position);
            } else {
                vec_copy(ship->waypoint, point);
                ship->lane_step = 1;
            }
        } else {
            neighbor_distances[0] = fast_vec_dist(lane_path + ship->lane_point, ship->goal);
            neighbor_distances[1] = fast_vec_dist(lane_path + (ship->lane_point + 2), ship->goal);
            if (neighbor_distances[0] < neighbor_distances[1]) ship->lane_step = -1;
            else ship->lane_step = 1;
            coll_project_point_on_segment(ship->waypoint, point, lane_path + (ship->lane_step + 1), moby->position);
        }
        arena_push_point_out(ship->waypoint, 0.0f);
        break;
    }
    case 2:
        if (fast_vec_dist(moby->position, ship->waypoint) < 2.0f) {
            ship->lane_state = 3;
            break;
        }
        qcopy(target, ship->waypoint);
        break;
    case 3: {
        if (fast_vec_dist(ship->current_position, flat) < 20.0f && (ship->is_leaving || path_clear)) {
            ship->lane_state = 4;
        } else {
            if (fast_vec_dist(moby->position, ship->waypoint) < 2.0f) {
                next_point = ship->lane_point + ship->lane_step;
                if (next_point < 0) {
                    WalkPathPickNext(moby, 1, 0, ((PathData_2160 *)g_ship_path_table[ship->lanes[ship->lane]])->points[0].f[3]);
                } else {
                    PathData_2160 *end = (PathData_2160 *)g_ship_path_table[ship->lanes[ship->lane]];
                    if (next_point >= end->count) WalkPathPickNext(moby, 1, 0, end->points[end->count - 1].f[3]);
                    else ship->lane_point = next_point;
                }
                qcopy(ship->waypoint, (Path_2160 *)g_ship_path_table[ship->lanes[ship->lane]] + (ship->lane_point + 1));
                arena_push_point_out(ship->waypoint, 0.0f);
            }
            qcopy(target, ship->waypoint);
        }
        break;
    }
    case 4:
        ship->lane_state = 0;
        break;
    }
    }
    moby_aim_at_target_offset_pal(moby, target);
    FastVecSub(point, target, moby->position);
    ship->goal_angle = moby_measure_step_angle(moby, point, 0);
}
