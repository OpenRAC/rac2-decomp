#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/space_ship.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/space_ship_pickup_slots.h"
#include "globals/ship_path_entry.h"

extern void arena_push_point_out(void *point, float extra);

/* The private data of the object, as far as this file uses it. */
typedef struct WalkPathPickNextVars {
    /* 0x00 */ u8 pad_00[0x352];
    /* 0x352 */ s16 unk_352;
    /* 0x354 */ u16 previous_lane;
    /* 0x356 */ s16 entry_end;
    /* 0x358 */ u8 pad_358[0x6];
    /* 0x35E */ s16 unk_35E;
    /* 0x360 */ u8 pad_360[0x4C];
    /* 0x3AC */ void *unk_3AC;
} WalkPathPickNextVars;


typedef union F32Bits {
    float f;
    unsigned int u;
} F32Bits;

extern ShipPathEntry *g_ship_path_table[];

typedef union Path_2160 { VecQuad q; float f[4]; int count; } Path_2160;
typedef struct PathData_2160 { int count; char pad04[12]; Path_2160 points[1]; } PathData_2160;
typedef struct State_2160 {
    char pad000[0x190]; int f190;
    char pad194[0x10C]; int paths[44];
    short state, direction, path, point;
    char pad358[8]; char waypoint[16];
    char pad370[8]; short avoiding;
    char pad37A[10]; unsigned short timer;
    char pad386[10]; char avoidance[16];
    char pad3A0[12]; char *target;
    char pad3B0[16]; char previous[16];
    char pad3D0[8]; int target_hit;
    char pad3DC[36]; char flat[16];
    char pad410[8]; int f418;
    char pad41C[32]; float angle;
} State_2160;
extern int WalkPathIsClear(Moby *, VecQuad *, VecQuad *);
extern int space_ship_trace_safe_point_ahead(void *);
extern void lane_store_nearest_point_as_current(void *, int);
extern void WalkPathPickNext(Moby *, int, int, float);
/* Steers the ship along its flight lanes toward a target point. It picks a lane, moves from point to point and goes around anything in the way. */
void WalkPathUpdate_pal(Moby *moby) {
    char target[16], flat[16], point[16];
    float neighbor_distances[2];
    State_2160 *ship = moby->pvars;
    int path_clear, avoid_active, path_mode, next_point;
    float target_distance;
    qcopy_nc(target, ship->target);
    qcopy_nc(flat, ship->target);
    arena_push_point_out(flat, 0.0f);
    if (ship->target == g_hero.motion.pos) path_clear = ship->target_hit;
    else path_clear = WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->target);
    if (!path_clear && ship->state == 0) ship->state = 1;
    avoid_active = 1;
    if (ship->state == 2) {
        if (WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->waypoint)) {
            ship->avoiding = 0; avoid_active = 0;
        }
    } else if (ship->state == 4) {
        if (path_clear) { ship->avoiding = 0; avoid_active = 0; }
    } else if (ship->target == g_hero.motion.pos && ship->target_hit) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (!ship->state && path_clear) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (ship->state == 3) {
        ship->avoiding = 0; avoid_active = 0;
    }
    if (avoid_active) {
        if (ship->avoiding && ship->f190 < 5) {
            if (fast_vec_dist(moby->position, ship->avoidance) < 10.0f) ship->avoiding = 0;
            qcopy(target, ship->avoidance);
        } else {
            if (space_ship_trace_safe_point_ahead(moby)) {
                qcopy(target, ship->avoidance);
                qcopy(ship->previous, moby->position);
            }
            ship->timer += 1;
        }
    }
    path_mode = ship->state;
    if (path_mode != 0) {
    switch (path_mode) {
    case 1: {
        Path_2160 *lane_path;
        lane_store_nearest_point_as_current(moby, 1);
        lane_path = (Path_2160 *)g_ship_path_table[ship->paths[ship->path]];
        qcopy_nc(point, lane_path + (ship->point + 1));
        ship->state = 2;
        target_distance = fast_vec_dist(lane_path + (ship->point + 1), ship->target);
        if (ship->point == 0) {
            if (fast_vec_dist(lane_path + 2, ship->target) < target_distance) {
                ship->direction = 1;
                coll_project_point_on_segment(ship->waypoint, point, lane_path + (ship->point + 2), moby->position);
            } else {
                vec_copy(ship->waypoint, point);
                ship->direction = -1;
            }
        } else if (ship->point == lane_path->count - 1) {
            if (fast_vec_dist(lane_path + (lane_path->count - 1), ship->target) < target_distance) {
                ship->direction = -1;
                coll_project_point_on_segment(ship->waypoint, point, lane_path + ship->point, moby->position);
            } else {
                vec_copy(ship->waypoint, point);
                ship->direction = 1;
            }
        } else {
            neighbor_distances[0] = fast_vec_dist(lane_path + ship->point, ship->target);
            neighbor_distances[1] = fast_vec_dist(lane_path + (ship->point + 2), ship->target);
            if (neighbor_distances[0] < neighbor_distances[1]) ship->direction = -1;
            else ship->direction = 1;
            coll_project_point_on_segment(ship->waypoint, point, lane_path + (ship->direction + 1), moby->position);
        }
        arena_push_point_out(ship->waypoint, 0.0f);
        break;
    }
    case 2:
        if (fast_vec_dist(moby->position, ship->waypoint) < 2.0f) {
            ship->state = 3;
            break;
        }
        qcopy(target, ship->waypoint);
        break;
    case 3: {
        if (fast_vec_dist(ship->flat, flat) < 20.0f && (ship->f418 || path_clear)) {
            ship->state = 4;
        } else {
            if (fast_vec_dist(moby->position, ship->waypoint) < 2.0f) {
                next_point = ship->point + ship->direction;
                if (next_point < 0) {
                    WalkPathPickNext(moby, 1, 0, ((PathData_2160 *)g_ship_path_table[ship->paths[ship->path]])->points[0].f[3]);
                } else {
                    PathData_2160 *end = (PathData_2160 *)g_ship_path_table[ship->paths[ship->path]];
                    if (next_point >= end->count) WalkPathPickNext(moby, 1, 0, end->points[end->count - 1].f[3]);
                    else ship->point = next_point;
                }
                qcopy(ship->waypoint, (Path_2160 *)g_ship_path_table[ship->paths[ship->path]] + (ship->point + 1));
                arena_push_point_out(ship->waypoint, 0.0f);
            }
            qcopy(target, ship->waypoint);
        }
        break;
    }
    case 4:
        ship->state = 0;
        break;
    }
    }
    moby_aim_at_target_offset_pal(moby, target);
    FastVecSub(point, target, moby->position);
    ship->angle = moby_measure_step_angle(moby, point, 0);
}
