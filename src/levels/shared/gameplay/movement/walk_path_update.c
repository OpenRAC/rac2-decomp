#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SpaceShipVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 pad_118[0xC];
    /* 0x124 */ f32 accel;
    /* 0x128 */ f32 brake_128;
    /* 0x12C */ f32 max_speed;
    /* 0x130 */ u8 pad_130[0xD0];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ u8 pad_210[0x1CC];
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ f32 unk_3E0;
    /* 0x3E4 */ u8 pad_3E4[0x2C];
    /* 0x410 */ f32 unk_410;
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ u8 pad_418[0x28];
    /* 0x440 */ void *unk_440;
    /* 0x444 */ u8 pad_444[0x14];
    /* 0x458 */ s32 brake_458;
    /* 0x45C */ u8 pad_45C[0x4];
    /* 0x460 */ s16 space_ship_tilt;
} SpaceShipVars;

/* The private data of the object, as far as this file uses it. */
typedef struct WalkPathIsClearVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
} WalkPathIsClearVars;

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

/* The private data of the object, as far as this file uses it. */
typedef struct LaneFindVars {
    /* 0x00 */ u8 pad_00[0x3AC];
    /* 0x3AC */ void *unk_3AC;
} LaneFindVars;

extern void ref_L22_003A4FF8_00(void);
extern int math_get_float_bit(int, float);

typedef struct RecordView {
    int count;
    unsigned char pad04[0x18];
    float angle;
} RecordView;

typedef union F32Bits {
    float f;
    unsigned int u;
} F32Bits;

extern RecordView *g_ship_path_table[];

/* func_L22_0039D708 is defined in L22_0039D708-main-g8.c. */

/* func_L22_003A15D0 is defined in L22_003A15D0-g8.c. */


/* func_L22_003A1ED8 is defined in L22_003A1ED8.c. */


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
extern void func_002F3AB0(void *, void *, void *);
extern float func_002F3C40(void *, void *);
extern int WalkPathIsClear(Moby *, VecQuad *, VecQuad *);
extern int space_ship_trace_safe_point_ahead(void *);
extern void arena_push_point_out(void *, float);
extern void lane_store_nearest_point_as_current(void *, int);
extern void WalkPathPickNext(Moby *, int, int, float);
extern void func_00321298(void *, void *, void *, void *);
extern void func_0032FEB8(void *, void *);
extern float func_0032A758(void *, void *, int);
/* Steers the ship along its flight lanes toward a target point. It picks a lane, moves from point to point and goes around anything in the way. */
void WalkPathUpdate(Moby *moby) {
    char target[16], flat[16], point[16];
    float neighbor_distances[2];
    State_2160 *ship = moby->pvars;
    int path_clear, avoid_active, path_mode, next_point;
    float target_distance;
    qcopy_nc(target, ship->target);
    qcopy_nc(flat, ship->target);
    arena_push_point_out(flat, 0.0f);
    if (ship->target == &g_hero.motion) path_clear = ship->target_hit;
    else path_clear = WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->target);
    if (!path_clear && ship->state == 0) ship->state = 1;
    avoid_active = 1;
    if (ship->state == 2) {
        if (WalkPathIsClear(moby, (VecQuad *)moby->position, (VecQuad *)ship->waypoint)) {
            ship->avoiding = 0; avoid_active = 0;
        }
    } else if (ship->state == 4) {
        if (path_clear) { ship->avoiding = 0; avoid_active = 0; }
    } else if (ship->target == ((char *)&g_hero + 0x80) && ship->target_hit) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (!ship->state && path_clear) {
        ship->avoiding = 0; avoid_active = 0;
    } else if (ship->state == 3) {
        ship->avoiding = 0; avoid_active = 0;
    }
    if (avoid_active) {
        if (ship->avoiding && ship->f190 < 5) {
            if (func_002F3C40(moby->position, ship->avoidance) < 10.0f) ship->avoiding = 0;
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
        target_distance = func_002F3C40(lane_path + (ship->point + 1), ship->target);
        if (ship->point == 0) {
            if (func_002F3C40(lane_path + 2, ship->target) < target_distance) {
                ship->direction = 1;
                func_00321298(ship->waypoint, point, lane_path + (ship->point + 2), moby->position);
            } else {
                *(VecQuad *)ship->waypoint = *(VecQuad *)point;
                ship->direction = -1;
            }
        } else if (ship->point == lane_path->count - 1) {
            if (func_002F3C40(lane_path + (lane_path->count - 1), ship->target) < target_distance) {
                ship->direction = -1;
                func_00321298(ship->waypoint, point, lane_path + ship->point, moby->position);
            } else {
                *(VecQuad *)ship->waypoint = *(VecQuad *)point;
                ship->direction = 1;
            }
        } else {
            neighbor_distances[0] = func_002F3C40(lane_path + ship->point, ship->target);
            neighbor_distances[1] = func_002F3C40(lane_path + (ship->point + 2), ship->target);
            if (neighbor_distances[0] < neighbor_distances[1]) ship->direction = -1;
            else ship->direction = 1;
            func_00321298(ship->waypoint, point, lane_path + (ship->direction + 1), moby->position);
        }
        arena_push_point_out(ship->waypoint, 0.0f);
        break;
    }
    case 2:
        if (func_002F3C40(moby->position, ship->waypoint) < 2.0f) {
            ship->state = 3;
            goto finish;
        }
        qcopy(target, ship->waypoint);
        break;
    case 3: {
        if (func_002F3C40(ship->flat, flat) < 20.0f && (ship->f418 || path_clear)) {
            ship->state = 4;
        } else {
            if (func_002F3C40(moby->position, ship->waypoint) < 2.0f) {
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
finish:
    func_0032FEB8(moby, target);
    func_002F3AB0(point, target, moby->position);
    ship->angle = func_0032A758(moby, point, 0);
}

extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);
extern void arena_push_point_out(void *, float);

/* Walks from FROM to TO in steps of 8 units, each point dropped by the placement helper, and
 * returns 1 when no segment of the walk hits anything. Points over 50 units apart fail. */
/* Checks that nothing blocks the straight way between two points. */
int WalkPathIsClear(Moby *moby, VecQuad *from, VecQuad *to) {
    struct { VecQuad end, step, previous, next, cursor, scaled; } points;
    WalkPathIsClearVars *vars = moby->pvars;
    int last_step;
    float remaining;

    if (fast_vec_dist(from, to) > 50.0f) return 0;
    qcopy(&points.end, to);
    arena_push_point_out(&points.end, vars->unk_114 + vars->unk_110);
    FastVecSub(&points.step, &points.end, from);
    vec_scale_to_length(&points.step, &points.step, 8.0f);
    qcopy(&points.cursor, from);
    qcopy(&points.previous, from);
    arena_push_point_out(&points.previous, vars->unk_114 + vars->unk_110);
    last_step = 0;
    do {
        remaining = fast_vec_dist(&points.cursor, &points.end);
        if (remaining < 8.0f) {
            if (remaining < 0.0f) return 1;
            vec_scale_to_length(&points.scaled, &points.step, remaining);
            last_step = 1;
            FastVecAdd(&points.next, &points.cursor, &points.scaled);
            arena_push_point_out(&points.next, vars->unk_114 + vars->unk_110);
        } else {
            FastVecAdd(&points.next, &points.cursor, &points.step);
            arena_push_point_out(&points.next, vars->unk_114 + vars->unk_110);
        }
        if (CollLine(&points.previous, &points.next, 0x12, 0, 0)) return 0;
        qcopy(&points.previous, &points.next);
        FastVecAdd(&points.cursor, &points.cursor, &points.step);
    } while (!last_step);
    return 1;
}

/* func_L22_003A2988 is defined in L22_003A2988-qcopy-barrier.c. */

/* func_L22_003A2A28 is defined in L22_003A2A28-qcopy-barrier.c. */

extern int list_is_key_missing(int);

/* Collects the set bit positions of VALUE, keeping those a null FLAG lets
 * through and, otherwise, those the shared table scan accepts. */
/* Lists which lanes are switched on in a bit mask. */
int lane_list_enabled_from_mask(float mask_value, int unused, int *lanes_out, int check_enabled) {
    int bit = 0;
    int count = 0;
    unsigned int mask;
    int *next_out;
    F32Bits bits;
    bits.f = mask_value;
    mask = bits.u;
    next_out = lanes_out;
    while (bit < 32) {
        if (mask & 1) {
            if (check_enabled == 0 || list_is_key_missing(bit) != 0) {
                *next_out = bit;
                next_out++;
                count++;
            }
        }
        bit++;
        mask >>= 1;
    }
    return count;
}

/* Tells which end of a lane is the entry end for the given mask bit. Returns 0 for the start or the last point number. */
int lane_get_entry_end(Moby *obj, int lane_slot, int bit) {
    char *lane_ids = obj->pvars + 0x2A0;
    int *slot = (int *)(lane_ids + lane_slot * 4);
    RecordView *rec;
    int last_point;
    rec = g_ship_path_table[*slot];
    if (math_get_float_bit(bit, rec->angle) != 0) return 0;
    rec = g_ship_path_table[*slot];
    last_point = rec->count - 1;
    rec = (RecordView *)((char *)rec + last_point * 16);
    math_get_float_bit(bit, rec->angle);
    return last_point;
}

/* Returns bit BIT of VALUE's raw pattern. */
/* Reads one bit of a number stored in a float. */
int math_get_float_bit(int bit, float value) {
    F32Bits bits;
    bits.f = value;
    return (bits.u >> bit) & 1;
}

/* Remembers the lane the ship just chose and keeps a short history of the last three lanes. */
void lane_remember_chosen(Moby *obj, int lane_id) {
    WalkPathPickNextVars *vars = obj->pvars;
    unsigned short previous_lane = vars->previous_lane;
    int i = (short)vars->unk_35E;
    char *history_slot;
    i = (i + 1) % 3;
    vars->unk_35E = (short)i;
    history_slot = (char *)vars + i * 2;
    *(unsigned short *)(history_slot + 0x358) = previous_lane;
    vars->previous_lane = lane_id;
}

extern void func_002F3AB0(void *, void *, void *);
extern float func_002F3C40(void *, void *);
extern int func_0031FC88(int);
extern int mask_is_single_bit_set_and_valid(float);
extern float func_002F3B88(void *, void *);
extern float func_002F39F0(float);
extern void func_002F3BB0(void *, void *, void *);
extern void func_0032A5F8(void *, void *, int);
extern void func_002F3D60(void *, void *, float);
typedef struct PathIds {
    char pad[0x2A0];
    int ids[32];
} PathIds;
/* Chooses the next lane for the ship at a junction. Depending on the mode it picks randomly, the nearest lane or the one that fits the ship's heading best. */
void WalkPathPickNext(Moby *moby, int mode, int skip_flagged, float lane_mask) {
    int lane_slots[4];
    char *entry_points[4];
    union Endpoint { int value; unsigned short half[2]; } entry_ends[4];
    char to_first[16], to_second[16], first_direction[16], second_direction[16], first_basis[48], second_basis[48];
    WalkPathPickNextVars *vars = moby->pvars;
    int count, i, chosen_index, blocked, entry_end, lane_slot;
    char *lane_path;
    float best, score;
    count = lane_list_enabled_from_mask(lane_mask, (int)moby, lane_slots, skip_flagged);
    if (!count) {
        int direction = vars->unk_352;
        vars->unk_352 = -direction;
        return;
    }
    if (!mode) {
        lane_slot = lane_slots[func_0031FC88(count)];
        entry_end = lane_get_entry_end(moby, lane_slot, (short)vars->previous_lane);
        vars->unk_352 = entry_end == 0 ? 1 : -1;
        vars->entry_end = entry_end;
        lane_remember_chosen(moby, lane_slot);
        return;
    }
    for (i = 0; i < count; i++) {
        lane_slot = lane_slots[i];
        entry_ends[i].value = lane_get_entry_end(moby, lane_slot, (short)vars->previous_lane);
        lane_path = (char *)g_ship_path_table[((PathIds *)vars)->ids[lane_slot]];
        if (!entry_ends[i].value) entry_points[i] = lane_path + *(int *)lane_path * 16;
        else entry_points[i] = lane_path + 16;
    }
    chosen_index = 0;
    switch (mode) {
    case 1: {
        int j, rejected;
        best = 30000.0f;
        for (j = 0; j < count; j++) {
            rejected = 0;
            if (skip_flagged) rejected = mask_is_single_bit_set_and_valid(*(float *)(entry_points[j] + 12));
            score = func_002F3C40(entry_points[j], vars->unk_3AC);
            if ((score < best && !rejected) || count == 1) {
                chosen_index = j;
                best = score;
            }
        }
        break;
    }
    case 3: {
        int k, rejected;
        best = -30000.0f;
        for (k = 0; k < count; k++) {
            rejected = 0;
            if (skip_flagged) rejected = mask_is_single_bit_set_and_valid(*(float *)(entry_points[k] + 12));
            func_002F3AB0(to_first, &g_hero.motion, moby->position);
            func_002F3AB0(to_second, entry_points[k], moby->position);
            score = func_002F3B88(to_first, to_second);
            if ((best < score && !rejected) || count == 1) {
                chosen_index = k;
                best = score;
            }
        }
        break;
    }
    case 2:
    default: {
        float bias = -0.35f;
        float closest = 30000.0f;
        int n;
        for (n = 0; n < count; n++) {
            blocked = 0;
            if (skip_flagged) blocked = mask_is_single_bit_set_and_valid(*(float *)(entry_points[n] + 12));
            func_002F3AB0(to_first, (char *)vars + 0x3F0, (char *)vars + 0x400);
            func_002F3AB0(to_second, entry_points[n], (char *)vars + 0x400);
            func_002F3D60(first_direction, to_first, 1.0f);
            func_002F3D60(second_direction, to_second, 1.0f);
            qcopy(first_basis, first_direction);
            qcopy(second_basis, second_direction);
            qcopy_nc(first_basis + 32, moby->rot_rows[2]);
            qcopy_nc(second_basis + 32, moby->rot_rows[2]);
            func_002F3BB0(first_basis + 16, first_basis + 32, first_basis);
            func_002F3BB0(second_basis + 16, second_basis + 32, second_basis);
            func_0032A5F8(first_basis, (char *)vars + 0x200, 0);
            func_0032A5F8(second_basis, (char *)vars + 0x200, 0);
            score = func_002F39F0(func_002F3B88(first_basis, second_basis) - bias);
            if ((score < closest && !blocked) || count == 1) {
                chosen_index = n;
                closest = score;
            }
        }
        break;
    }
    }
    if (entry_ends[chosen_index].value == 0) {
        lane_slot = lane_slots[chosen_index];
        vars->unk_352 = 1;
    } else {
        lane_slot = lane_slots[chosen_index];
        vars->unk_352 = -1;
    }
    vars->entry_end = entry_ends[chosen_index].half[0];
    lane_remember_chosen(moby, lane_slot);
}



typedef struct PathState {
    char pad[0x2A0];
    int ids[32];
    char pad320[0x20];
    int other_id;
} PathState;
typedef struct PathRec {
    int count;
    int pad[3];
    VecQuad pts[1];
} PathRec;
extern VecQuad g_spawn_point;
extern void pickup_reset_tables(char *);
extern int math_random_int_below(int);
extern void *memset(void *, int, unsigned int);
extern void SpawnRandomKindAt(void *, int);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecScale(void *, void *, float);

/* Picks seven different points at random from the 32 paths in ST->ids and spawns an object at
 * each one, skipping five of the paths, then probes the points of the other_id path, spawning
 * once per hit, up to 27 times. CUMULATIVE[i] is the number of segments before path i. The two
 * `% 3` results are unused: retail keeps only their zero-divisor guards (divisor 3, `beql`,
 * `break 0,7`), so the dividend is a reconstruction. */
/* Spawns the first pickups around the arena. Seven are placed at random spots on the lanes and some more along one special lane. */
void pickup_spawn_initial(Moby *moby) {
    struct {
        int cumulative[32];
        int selected[7];
        VecQuad point, low, normal;
    } work;
    PathState *vars = moby->pvars;
    PathRec *special_path;
    int segment_total = 0, i, j, next, unused, segment, duplicate, point_count, spawn_count;
    VecQuad *path_point;

    pickup_reset_tables(moby);
    math_random_int_below(3);
    memset(work.selected, -1, 28);
    for (i = 0; i < 32; i++) {
        work.cumulative[i] = segment_total;
        segment_total += g_ship_path_table[vars->ids[i]]->count - 1;
    }
    for (i = 0; i < 7; i++) {
        duplicate = 1;
        do {
            segment = math_random_int_below(segment_total);
            for (j = 0; j < 7; j++) {
                if (segment == work.selected[j]) {
                    duplicate = 1;
                    break;
                }
                if (j == 6) duplicate = 0;
            }
        } while (duplicate == 1);
        work.selected[i] = segment;
        for (j = 0; j < 32; j = next) {
            if (j == 31) {
                qcopy_nc(&work.point, (char *)((segment - work.cumulative[31]) * 16 + (int)g_ship_path_table[vars->ids[31]]) + 16);
                break;
            }
            next = j + 1;
            if (segment >= work.cumulative[j] && segment < work.cumulative[next]) {
                qcopy_nc(&work.point, (char *)((segment - work.cumulative[j]) * 16 + (int)g_ship_path_table[vars->ids[j]]) + 16);
                break;
            }
        }
        if (j != 10 && j != 27 && j != 28 && j != 31 && j != 15) {
            unused = i % 3;
            SpawnRandomKindAt(&work.point, 0);
        }
    }
    special_path = (PathRec *)g_ship_path_table[vars->other_id];
    point_count = special_path->count;
    for (i = 0, spawn_count = 0; i < point_count && spawn_count < 27; i++) {
        unused = i % 3;
        path_point = &special_path->pts[i];
        gravity_get_up_direction(path_point, &work.normal, 0);
        FastVecScale(&work.point, &work.normal, 6.0f);
        FastVecScale(&work.low, &work.normal, -3.0f);
        FastVecAdd(&work.point, &work.point, path_point);
        FastVecAdd(&work.low, &work.low, path_point);
        if (CollLine(&work.low, &work.point, 0x12, 0, 0)) {
            SpawnRandomKindAt(&g_spawn_point, 1);
            spawn_count++;
        }
    }
}

/* func_L22_003A3B50 is defined in L22_0039D708-g8.c. */

/* func_L22_003A3D50 is defined in L22_003A3D50-g8.c. */

/* func_L22_003A4128 is defined in L22_003A4128.c. */

/* func_L22_003A42E8 uses the profile in L22_003A42E8-g8.c. */


typedef struct Ctl {
    int f0;
    int f4;
    int f8;
} Ctl;

extern Ctl *g_space_ship_pickup_slots[1] __attribute__((sda));
extern void func_00316B30(void *, int, void *);
extern void func_0039CDC0(void *, void *, int, int, int);

/* Runs the two optional child passes while the controller's counter lasts. */
/* Runs the effect for the ship's attached part once for each side, then counts one use down. */
void space_ship_run_attached_part_effect(Moby *moby, int side_mask, int target, int a3, int force) {
    SpaceShipVars *vars = moby->pvars;
    char point[16];
    if (g_space_ship_pickup_slots[0]->f8 == 0) return;
    if (side_mask & 1) {
        func_00316B30(vars->unk_440, 3, point);
        func_0039CDC0(vars->unk_440, point, target, a3,
                      force != 0 || g_space_ship_pickup_slots[0]->f0 != 0);
    }
    if (side_mask & 2) {
        func_00316B30(vars->unk_440, 4, point);
        func_0039CDC0(vars->unk_440, point, target, a3,
                      force != 0 || g_space_ship_pickup_slots[0]->f0 != 0);
    }
    g_space_ship_pickup_slots[0]->f8 = g_space_ship_pickup_slots[0]->f8 - 1;
}

/* func_L22_003A4938 is defined in L22_0039D708-scan.c. */

extern float g_planet_radius __attribute__((sda));
extern void func_002F3AB0(void *, void *, void *);
extern void func_002F3D60(void *, void *, float);
extern void func_002F3AF0(void *, void *, float);
extern void func_002F3A80(void *, void *, void *);
extern void lane_find_nearest_point(void *, void *, void *, int);
extern void arena_push_point_out(void *, float);

/* Builds the sub-object's three local matrices around its fixed offset and
 * hands the result to the placement helper. */
/* Works out a point just ahead of the ship and finds the nearest lane point to it, to aim at. */
void lane_find_point_ahead_of_ship(Moby *moby) {
    char ahead[16];
    char back[16];
    char aim[16];
    LaneFindVars *vars = moby->pvars;
    func_002F3AB0(ahead, moby->position, (char *)vars + 0x3F0);
    func_002F3D60(ahead, ahead, g_planet_radius * 4.0f);
    func_002F3AF0(back, g_hero.moby->rot_rows[2], -g_planet_radius * 4.0f);
    func_002F3A80(aim, ahead, back);
    func_002F3AF0(aim, aim, 0.5f);
    func_002F3A80(aim, aim, (char *)vars + 0x3F0);
    lane_find_nearest_point(moby, (char *)vars + 0x3B0, aim, 1);
    arena_push_point_out((char *)vars + 0x3B0, 0.0f);
    vars->unk_3AC = (char *)vars + 0x3B0;
}

/* Calls a level helper and always says it worked. */
int level_call_helper_return_true(void) {
    ref_L22_003A4FF8_00();
    return 1;
}
