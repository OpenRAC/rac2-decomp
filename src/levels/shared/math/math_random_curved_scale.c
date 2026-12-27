#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby_blocks.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "pvars/lamp_controller.h"
#include "pvars/blinking_lamp.h"

typedef struct RouteNode {
    int path;
    unsigned char neighbors[4];
    unsigned char portals[4];
    unsigned short flags;
    unsigned char unused[18];
} RouteNode;
extern LevelPath *g_paths_l02[];
extern int path_find_route_node_containing_point(void *, RouteNode *, int, int *);
extern float moby_clamp_heading_to_gap(void *, void *, void *, float, float);

/* Subtracts one 4-number vector from another and stores the result. */
ASM_FUNC("asm/levels", vec_subtract_vec4);

/* Returns the squared flat distance between two points. */
ASM_FUNC("asm/levels", vec_distance_squared_xy);

/* Returns scale * (1 - r*r) for a random r in [0, 1), so results cluster near the full scale. */
float math_random_curved_scale(float scale)
{
  float random_fraction = ((float) (0xFFF & (rand() >> 16))) * (1.0f / 4096.0f);
  float curve;
  curve = random_fraction * random_fraction;
  curve = 1.0f - curve;
  return curve * scale;
}

extern float math_random_curved_scale(float scale);

/* Makes a flat offset of random length that points in a random direction. */
void math_random_planar_offset(float *outVec, float radius) {
    float angle = math_random_angle();
    float length = math_random_curved_scale(radius);

    vec_clear_128(outVec);
    outVec[0] = FastCos(angle) * length;
    outVec[1] = FastSin(angle) * length;
}

extern unsigned int g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));
extern void moby_switch(Moby *entity, int enabled);

/* Walk the 16-bit stream the table entry points at; a negative word ends it. */
/* Switches every moby of a group on or off. */
void moby_switch_group(int groupId, int enabled) {
    short *entry;

    if (g_moby_group_lists_l02[groupId] != 0) {
        entry = (short *)g_moby_group_lists_l02[groupId];
        do {
            moby_switch(&g_moby_pool_start_l02[*(unsigned short *)entry & 0x7FFF], enabled);
        } while (*entry++ >= 0);
    }
}

/* Pack the three words the callee fills in behind a marker bit. */
/* Packs three numbers describing an object into one handle number. */
int moby_pack_handle(char *object) {
    int w0;
    int w4;
    int w8;
    int packed;

    get_moby_color(object, &w0, &w4, &w8);
    packed = (w4 << 8) | 0x80000000;
    return (w8 << 16) | packed | w0;
}

extern Cuboid *g_cuboids_l02 __attribute__((section(".sdata")));
extern void part_start_record_effect_by_level_kind(char *arg0, char *arg1, int arg2);

/* Index -1 means "no record". */
/* Starts an effect for a record by its index, and does nothing if the index is empty. */
void part_start_record_effect_by_index(int index, int param) {
    Cuboid *record;

    if (index != -1) {
        record = &g_cuboids_l02[index];
        part_start_record_effect_by_level_kind(record->position, record->rotation, param);
    }
}

/* Starts an effect whose variant depends on the current setting, then runs an optional follow-up. */
void part_start_record_effect_by_level_kind(char *first, char *second, int extra) {
    int variant = 0;

    switch (g_hero.vehicle_mode) {
    case 1:
        variant = 0x3F;
        break;
    case 2:
        variant = 0x56;
        break;
    }
    hero_reset_position_and_direction(first, second, variant, 1);
    if (extra != -1)
        cam_reset_entry(extra);
}

/* Makes a vector of the given length that points the way the object faces. */
void moby_build_forward_vector(char *object, float *outVec, float length) {
    float *out = outVec;
    char *obj = object;

    vec_clear_128(out);
    *out = length;
    matrix_mul_vec3(out, out, (const float *)(obj + 0xC0));
}

extern float vec_get_heading_angle(char *arg0, float *arg1, char *transform);

/* Copy the incoming 16-byte record to a local, hand both to the two calls. */
/* Checks how far the object would move from the given position and returns a clamped result. */
float moby_measure_step_angle(char *object, VecQuad *input, char *transform) {
    VecQuad localCopy = *input;

    return math_fabs(vec_get_heading_angle(object, (float *)&localCopy, transform));
}

extern int moby_count_group_side_toward_target(Moby *a0, float *a1, int a2);

/* The shared lookup takes the record index as a third argument; the retail wrapper hands it
   only two, so the call goes through a two-parameter prototype. */
/* Counts which side of the object its group members are on, looking toward the other object. */
int moby_count_group_side_from_object(void *object, void *other) {
    return ((int (*)(void *, void *))moby_count_group_side_toward_target)(object, (char *)other + 0x10);
}

extern void euler_to_matrix(float *matrix, float *quat);
extern void matrix_from_basis_rows(void *dst, void *src);

/* Counts the group members on each side of the line toward the target and returns the difference. */
int moby_count_group_side_toward_target(Moby *object, float *target, int index) {
    float quat[4];
    float vec[4];
    float mat[16];
    float best;
    int count;
    short *p;
    Moby *entity;

    if (index == -1) {
        index = (int)(unsigned char)object->group;
        if (index == -1)
            return 0;
    }
    best = 0.0f;
    count = 0;
    vec_clear_128(quat);
    quat[2] = fast_arc_tan(target[0] - object->position[0],
                                   target[1] - object->position[1]);
    euler_to_matrix(mat, quat);
    matrix_from_basis_rows(mat, mat);
    p = (short *)g_moby_group_lists_l02[index];
    do {
        entity = &g_moby_pool_start_l02[*(unsigned short *)p & 0x7FFF];
        if ((char)entity->state >= 0 && entity != object) {
            FastVecSub(vec, entity->position, object->position);
            matrix_mul_vec3(vec, vec, mat);
            if (best < vec[1])
                count--;
            else
                count++;
        }
    } while (*p++ >= 0);
    return count;
}

/* Finds a route through linked areas to the target and turns the heading toward the next gap. */
int ComputeRegionRouteHeading(float *position, float *target, float *heading, RouteNode *nodes, int count, int *sourceNode, int *targetNode, float override, float margin) {
    unsigned char visited[256];
    int i, j, found, portal, step, routeDepth;
    int layer;
    LevelPath *path;
    float angle;
    *heading = fast_arc_tan(target[0] - position[0], target[1] - position[1]);
    if (override != 0.0f)
        *heading = FastAddRotations(override, *heading);
    if (!path_find_route_node_containing_point(position, nodes, count, sourceNode))
        return 0;
    if (!path_find_route_node_containing_point(target, nodes, count, targetNode))
        return 0;
    if (nodes[*targetNode].flags & 1)
        return 0;
    if (*sourceNode == *targetNode)
        return 1;
    {
        int clear;
        for (clear = 0; clear < count; clear++)
            visited[clear] = 0;
    }
    found = -1;
    portal = -1;
    visited[*targetNode] = 1;
    for (layer = 1; layer < 50; layer++) {
        for (i = 0; i < count; i++) {
            if (visited[i] == layer) {
                for (j = 0; j < 4; j++) {
                    unsigned int neighbor = nodes[i].neighbors[j];
                    if (!(neighbor & 0x80) && !visited[neighbor] && ((nodes[neighbor].flags ^ 1) & 1)) {
                        visited[neighbor] = layer + 1;
                        if (neighbor == *sourceNode) {
                            portal = nodes[i].portals[j];
                            found = i;
                        }
                    }
                }
            }
            if (found != -1)
                break;
        }
        if (found != -1)
            break;
    }
    if (found == -1)
        return 0;
    path = g_paths_l02[nodes[found].path];
    angle = *heading;
    routeDepth = visited[found];
    if (routeDepth >= 3) {
        int edge;
        step = routeDepth - 1;
        for (edge = 0; edge < 4; edge++) {
            if (visited[nodes[found].neighbors[edge]] == step) {
                int offset = nodes[found].portals[edge] * 16;
                angle = moby_clamp_heading_to_gap((char *)((u8 *)path + 0x10 + offset), (char *)((u8 *)path + 0x20 + offset), position, angle, margin);
                break;
            }
        }
    }
    *heading = moby_clamp_heading_to_gap(&path->points[portal], (char *)&path->points[portal + 1], position, angle, margin);
    return 1;
}

extern float fast_subtract_rotations(float a, float b);

/* Clamps a heading towards the gap between two points as seen from the position: its
   difference from the middle direction is limited by math_fabs of half the gap's angle.
   The heading argument itself holds the clamped difference, so it lives across blocks and is
   allocated globally, after the block-local first direction has taken $f21, as in retail. */
/* Turns a heading toward a gap between two points without turning too far. */
float moby_clamp_heading_to_gap(void *gapStart, void *gapEnd, void *position, float angle, float margin) {
    float gapDir[4];
    float leftPoint[4];
    float rightPoint[4];
    float half;
    float start;
    float mid;
    float limit;

    FastVecSub(gapDir, gapEnd, gapStart);
    vec_scale_to_length(gapDir, gapDir, margin);
    FastVecAdd(leftPoint, gapStart, gapDir);
    FastVecSub(rightPoint, gapEnd, gapDir);

    start = fast_arc_tan(leftPoint[0] - *(float *)position, leftPoint[1] - *(float *)((char *)position + 4));
    half = fast_subtract_rotations(fast_arc_tan(rightPoint[0] - *(float *)position,
                                       rightPoint[1] - *(float *)((char *)position + 4)), start) * 0.5f;
    mid = FastAddRotations(half, start);
    angle = fast_subtract_rotations(angle, mid);
    limit = math_fabs(half);
    if (limit < angle)
        angle = limit;
    limit = -limit;
    if (angle < limit)
        angle = limit;
    return FastAddRotations(angle, mid);
}

extern int point_in_path_xy(float *p, float *v, int n);

/* Finds the route node whose path polygon holds the point: the cached node *index first, then
   every other node whose position (+0x10) is within its radius (+0x1C) of the point. The
   position's address is a single-use giv, which loop.c never combines with the node's own
   address, so retail walks two pointers; walking them by hand lets them fold into one. */
int path_find_route_node_containing_point(void *point, RouteNode *nodes, int count, int *index) {
    int i;

    if (*index != -1) {
        char *entry;
        int n;
        entry = (char *)g_paths_l02[nodes[*index].path];
        n = *(int *)entry;
        entry += 0x10;
        if (point_in_path_xy(point, entry, n) != 0)
            return 1;
    }
    for (i = 0; i < count; i++) {
        if (i != *index
            && vec_distance_xy(point, &nodes[i].unused[2]) <= *(float *)((char *)&nodes[i] + 0x1C)) {
            char *entry;
            int n;
            entry = g_paths_l02[nodes[i].path];
            n = *(int *)entry;
            entry += 0x10;
            if (point_in_path_xy(point, (float *)entry, n) != 0) {
                *index = i;
                return 1;
            }
        }
    }
    *index = -1;
    return 0;
}

extern MoveController *moby_get_move_controller(char *a0);
extern int moby_step_controller(void *a0, void *a1, float f12);

/* Runs one movement controller step with the controller's flags replaced, and its maximum speed
   and acceleration too when positive, then restores them. Returns the step's status, or 8 if the
   moby has no controller. */
int moby_move_to_target_temp_limits(void *moby, void *target, int flags, float step_amount, float max_speed, float acceleration) {
    MoveController *controller;
    int saved_flags;
    float saved_max_speed;
    float saved_acceleration;
    int status;

    controller = (char *)moby_get_move_controller(moby);
    if (controller == 0)
        return 8;
    saved_flags = controller->flags;
    saved_max_speed = controller->max_speed;
    controller->flags = flags;
    if (0.0f < max_speed)
        controller->max_speed = max_speed;
    saved_acceleration = controller->accel;
    if (0.0f < acceleration)
        controller->accel = acceleration;
    status = moby_step_controller(moby, target, step_amount);
    controller->flags = saved_flags;
    controller->max_speed = saved_max_speed;
    controller->accel = saved_acceleration;
    return status;
}

extern int moby_check_move_target_reachable(char *moby, char *arg1);

/* Works out the offset from the object to a point and checks it. */
int moby_check_target_point_from_offset(Moby *object, void *target) {
    int offset[4];

    FastVecSub(offset, target, object->position);
    return moby_check_move_target_reachable(object, offset);
}

extern int g_spherical_world_l02 __attribute__((sda));
extern int moby_turn_to_yaw(char *a0, float f12);
extern MoveController *moby_get_move_controller(char *a0);
extern float moby_aim_at_target(char *a0, void *a1, char *a2, void *a3);

/* Turns the moby toward an offset. With the tether lock off it starts a turn to that heading and
   returns that call's result; otherwise it returns 1 when the heading error left after turning
   is within the controller's limit, and 0 when it is not or there is no controller. */
int moby_check_move_target_reachable(char *moby, char *offset) {
    MoveController *controller;
    float heading_error;

    if (g_spherical_world_l02 == 0)
        return moby_turn_to_yaw(moby, fast_arc_tan(*(float *)offset, *(float *)(offset + 4)));

    controller = moby_get_move_controller(moby);
    if (controller == 0)
        return 0;
    heading_error = moby_aim_at_target(moby, controller, offset, 0);
    if (controller->walk_angle < heading_error)
        return 0;
    return 1;
}

extern MoveController *moby_get_move_controller(char *a0);

/* Launches the moby's movement controller toward a point: stores the gravity value, sets a
   horizontal velocity of the given speed and the vertical launch speed needed to reach the
   point. Returns 0 if the moby has no controller. */
int moby_aim_move_record_at_target(Moby *moby, char *target_position, float horizontal_speed, float gravity) {
    MoveController *controller = moby_get_move_controller(moby);

    if (controller == 0)
        return 0;
    controller->gravity = gravity;
    FastVecSub(controller->velocity, target_position, moby->position);
    *(int *)&controller->velocity[2] = 0;
    vec_scale_to_length(controller->velocity, controller->velocity, horizontal_speed);
    controller->velocity[2] = weapon_compute_shot_launch_speed(moby->position, target_position, 0, horizontal_speed, -gravity);
    return 1;
}

/* The private data of the object, as far as this file uses it. */

/* The private data of the object, as far as this file uses it. */

/* The private data of the object, as far as this file uses it. */
typedef struct MobyFinishVars {
    /* 0x00 */ u8 pad_00[0xFC];
    /* 0xFC */ void *child;
} MobyFinishVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NanotechCrateVars {
    /* 0x00 */ u8 pad_00[0xFC];
    /* 0xFC */ u32 child;
    /* 0x100 */ u32 unk_100;
} NanotechCrateVars;

extern float moby_measure_step_angle(char *, VecQuad *, char *);

extern void moby_build_forward_vector(char *, float *, float);
extern void vec_transform_and_set_height(char *, char *, char *, float, char *);
extern void vec_clamp_length(float *, float);
extern float vec_get_horizontal_offset_length(char *, char *, char *);
/* This wrapper forwards its live a1/a2/f12 into gravity_offset_position. */
extern void moby_mix_on_inner_data(u8 *, float *, float *, float);
extern float vec_get_vertical_offset(char *, char *, char *);
extern void math_approach_target_with_braking(float *, float, float, float, float);

/* Moves the object toward its target, speeding up and slowing down smoothly, and keeps it at the right height. */
void moby_steer_toward_target_l02(Moby *object, MoveController *data, void *target, VecQuad *input, void *unused0, void *unused1, char *transform) {
    Vec4 desired, change;
    float vertical;
    float heading, distance, speed, height, drop;
    if (!(data->flags & 0x10))
        moby_aim_at_target(object, data, input, transform);
    heading = 0.0f;
    if (!(data->flags & 0x10))
        heading = moby_measure_step_angle(object, input, transform);
    if (data->walk_angle < heading) {
        vec_clear_128(&desired.q);
    } else {
        float gap;
        distance = fast_vec_dist(object->position, target);
        data->target_distance = distance;
        gap = data->arrive_distance;
        if (distance <= gap) {
            qzero(&desired);
        } else {
            gap = distance - gap;
            speed = square_root((gap + gap) * data->braking);
            if (data->max_speed < speed)
                speed = data->max_speed;
            moby_build_forward_vector(object, desired.f, speed);
        }
    }
    FastVecSub(change.f, desired.f, data->velocity);
    vec_transform_and_set_height(object, &change, (char *)&change, 0.0f, transform);
    if (FastVecDot(&desired, data->velocity) > 0.0f)
        vec_clamp_length(change.f, data->accel);
    else
        vec_clamp_length(change.f, data->braking);
    FastVecAdd(data->velocity, data->velocity, &change);
    data->speed = vec_get_horizontal_offset_length(object, data->velocity, transform);
    if (!(data->flags & 4)) {
        height = gravity_get_center_distance(object->position);
        if (data->ground_height < height) {
            moby_mix_on_inner_data((u8 *)object, data->velocity, data->velocity, data->gravity);
            if (data->ground_frames == 0)
                data->result |= 0x20;
        } else {
            vertical = vec_get_vertical_offset(object, data->velocity, transform);
            drop = vertical;
            if (data->ground_height - height < drop)
                vertical = data->ground_height - height;
            else if (vertical < 0.0f)
                vertical = 0.0f;
            math_approach_target_with_braking(&vertical, data->ground_height - height, PER_SEC_SQ(40), PER_SEC_SQ(40), 1.0f);
            vec_transform_and_set_height(object, data->velocity, data->velocity, vertical, transform);
        }
    }
}

extern CollisionHit g_collision_hit_l02;

/* Casts a line through the moby along the direction at its position, from just above to just
   below it, and stores in the controller the ground height, two words of the hit and the surface
   normal, or zeros on a miss. */
void coll_probe_ground_ahead(Moby *moby, MoveController *controller) {
    float up_direction[4];
    float line_start[4];
    float line_end[4];
    CollisionHit *hit_info;

    gravity_get_up_direction(moby->position, up_direction, 1);
    vec_scale_to_length(line_start, up_direction, controller->max_step_up + 0.1f);
    vec_scale_to_length(line_end, up_direction, -controller->max_step_down - 0.1f);
    FastVecAdd(line_start, line_start, moby->position);
    FastVecAdd(line_end, line_end, moby->position);
    if (CollLine(line_start, line_end, 0, moby, 0)) {
        controller->ground_height = gravity_get_center_distance(g_collision_hit_l02.point.i);
        hit_info = &g_collision_hit_l02;
        controller->ground_moby = hit_info->moby;
        controller->ground_shape = hit_info->surface;
        vec_scale_to_length(controller->ground_normal, g_collision_hit_l02.normal.f, 1.0f);
    } else {
        controller->ground_height = 0;
        controller->ground_moby = 0;
        controller->ground_shape = 0;
        vec_clear_128(controller->ground_normal);
    }
}

/* Works out the offset from the object to a point and aims at it. */
int moby_aim_at_target_offset(Moby *object, char *target) {
    int offset[4];

    FastVecSub(offset, target, object->position);
    return coll_update_controller(object, target, offset);
}

extern int math_lerp_int_fraction(int a0, int a1, float f12);
extern unsigned char *g_enemy_spawn_id_ptr;
extern int rand(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 *unk_04;
    /* 0x08 */ s16 *range;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
} EnemySpawnRecordConfig;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *config;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 pad_16[0x2];
    /* 0x18 */ s32 extra;
} EnemySpawnRecordAim;

/* Build one enemy record: pick its kind, place it, and aim it. */
void *enemy_spawn_record(void *origin, void *direction, EnemySpawnRecordConfig *config, void *flag, int extra) {
    float offset[4];
    Particle *rec;
    EnemySpawnRecordAim *aim;
    short *range;
    short *values;
    int *pair;
    float roll;
    float fraction;

    rec = (unsigned char *)part_alloc(PARTICLE_KEYFRAMED);
    if (rec != 0) {
        rec->draw_range = (unsigned char)(FloatToInt(0.04f) - 0x60);
        rec->blend = (flag != 0) ? 0x48 : 0x44;
        rec->shape = 0;
        rec->texture = *g_enemy_spawn_id_ptr;
        rec->spin = (unsigned char)rand();
        roll = math_random_float_range(0.0f, 1.0f);

        range = config->range;
        fraction = roll / IntToFloat(range[1] - range[0]);

        pair = *(int **)(config);
        rec->color = math_lerp_int_fraction(pair[0], pair[1], fraction);

        values = config->unk_04;
        rec->size = ((float)values[0] + fraction * (float)(values[1] - values[0])) * 1000.0f;

        FastVecScale(offset, direction, roll);
        FastVecAdd(rec->position, origin, offset);

        rec->timer = (short)(config->unk_10 - (roll > 0.5f));

        aim = rec->data;
        FastVecScale(aim, direction, roll * config->unk_14);
        aim->extra = extra;
        aim->config = config;
        aim->unk_14 = 0;
    }

    return rec;
}

/* sda: the bare load `lui $v1 ; lw $v1,%lo($v1)` retail has twice; a plain extern keeps the %hi
   in a saved register across the calls. */
extern int g_current_map_index __attribute__((sda));
extern LevelChunks g_level_chunks_l02;
extern CameraSystem g_camera_l02;
extern int g_moby_group_count_l02 __attribute__((sda));
extern void moby_set_state(void *a0, int a1, int a2);
extern void InitRailGroupMembers(unsigned char *a0, int a1);
extern void target_update_moving_on_path(unsigned char *a0);
extern void lamp_draw_all_glows(void *arg0);

/* State machine of the controller object that owns a group id list. On level 13 it retires
   itself (+0x30 = 0xFF, bits 0 and 6 of +0x34 set, bit 12 cleared) once the resident float is
   past 89 or the resident word is 0x74. State 0 runs InitRailGroupMembers; state 1 switches the
   whole group off (+0x31 cleared, bit 0 of +0x34 set) when the record test passes, then runs
   target_update_moving_on_path and queues lamp_draw_all_glows; state 2 switches the group back on. */
void lamp_controller_update(Moby *controller) {
    LampControllerVars *vars = controller->pvars;

    if (g_current_map_index == LEVEL_BOLDAN) {
        if (89.0f < g_hero.motion.pos[2] || g_hero.state.current == HERO_STATE_FATAL_FALL) {
            controller->update_dist = 0xFF;
            controller->flags = (controller->flags | 0x41) & 0xEFFF;
            controller->collision = 0;
            return;
        }
        controller->flags = (controller->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        controller->collision = controller->pclass->collision;
    }
    if (controller->flags & MOBY_NO_UPDATE)
        return;
    if (g_level_chunks_l02.current != 0)
        return;
    switch (controller->state) {
    case 0:
        InitRailGroupMembers(controller, controller->group);
        break;
    case 1:
        /* each walk has its own idPtr and entity: retail gives the two walks different registers */
        if (vars->unk_0_c != -1 && coll_point_inside_region(g_camera_l02.pos, vars->unk_0_c) != 0) {
            unsigned short *idPtr;
            Moby *entity;

            idPtr = g_moby_group_lists_l02[controller->group];
            while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
                   ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
                entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
                if (entity == 0)
                    break;
                entity->in_view = 0;
                entity->flags |= MOBY_HIDDEN;
                idPtr++;
            }
            moby_set_state(controller, 2, -1);
        }
        target_update_moving_on_path(controller);
        if (g_current_map_index != LEVEL_BOLDAN || !(89.0f < g_hero.motion.pos[2]))
            gfx_add_draw_callback_first(lamp_draw_all_glows, controller);
        break;
    case 2:
        if (coll_point_inside_region(g_camera_l02.pos, vars->unk_0_c) == 0) {
            unsigned short *idPtr;
            Moby *entity;

            idPtr = g_moby_group_lists_l02[controller->group];
            while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
                   ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
                entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
                if (entity == 0)
                    break;
                entity->in_view = 1;
                entity->flags &= ~MOBY_HIDDEN;
                idPtr++;
            }
            moby_set_state(controller, 1, -1);
        }
        break;
    }
}

extern int FastDecTimer(void *p);

/* Toggle the lamp and hand the new state to the colour routine. */
void blinking_lamp_update(Moby *moby) {
    BlinkingLampVars *vars = moby->pvars;

    if (moby->oclass != MOBY_CLASS_LAMP_CONTROLLER)
        return;
    if (FastDecTimer(&vars->timer) != 0) {
        vars->timer = 0x32;
        vars->unk_8_c = (vars->unk_8_c == 0);
    }
    moby->glow_color = FastTweenColor(moby->glow_color,
        vars->unk_8_c != 0 ? 0x50787878 : 0x50141414, 0.15f);
}

extern void lamp_draw_group_glows_a(Moby *moby);
extern void scenery_ship_draw_group_glows(Moby *moby);
extern void lamp_draw_group_glows_b(Moby *moby);
extern void lamp_draw_group_glows_c(Moby *moby);
extern void part_draw_group_glows_a(Moby *moby);
extern void part_draw_group_glows_b(Moby *moby);
extern void part_draw_group_glows_double(Moby *moby);
extern void part_draw_group_glows_c(Moby *moby);

/* Draws the glow effects of every kind of lamp in the controller's group. */
void lamp_draw_all_glows(void *controller) {
    lamp_draw_group_glows_a(controller);
    scenery_ship_draw_group_glows(controller);
    lamp_draw_group_glows_b(controller);
    lamp_draw_group_glows_c(controller);
    part_draw_group_glows_a(controller);
    part_draw_group_glows_b(controller);
    part_draw_group_glows_double(controller);
    part_draw_group_glows_c(controller);
}

extern int fast_bsphere_check(void *buf, float value);
extern void DrawOrientedQuadsAtPoints(void *a0, void *a1, int a2, unsigned int a3, int t0, int t1, float f12, float f13, float f14);

/* What the glows below read from the objects of a group. */
typedef struct {
    u8 pad_00[0x1C];
    f32 glow_phase; /* 0x1C: goes down from 0 to -8 and starts again */
    u8 pad_20[0x58];
    f32 glow_size; /* 0x78 */
    u8 pad_7C[0x1C];
    s32 view_radius; /* 0x98 */
    u8 pad_9C[4];
    Vec4 glow_points[3]; /* 0xA0 */
} GroupGlowVars;

/* Walks the object's group id list: every entity of kind 0x9B0 in state 1 that passes the
   visibility test gets its phase at +0x1C advanced (while the flag word is clear) and one effect
   call. */
void lamp_draw_group_glows_a(Moby *controller) {
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    float bounds[4];
    int animate;

    if (controller->group == 0xFF)
        return;
    animate = game_is_playing();
    idPtr = g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                (entity->flags & MOBY_HIDDEN) == 0 && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER &&
                entity->state == 1) {
                if (animate != 0) {
                    vars->glow_phase -= 0.1f;
                    if (vars->glow_phase <= -8.0f)
                        vars->glow_phase += 8.0f;
                }
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 3, 0x60804040, 0x204090, 0x17, vars->glow_size * 0.8f, vars->glow_size * 5.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Walk the object's group list: every entity of kind 0x9B7 in state 1 that is in view gets one
   effect call. While the resident flag word is clear, its object's phase (+0x1C) first steps
   down by 0.1, and up by 8 once it reaches -8. */
void scenery_ship_draw_group_glows(Moby *controller) {
    float bounds[4];
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    int animate;

    if (controller->group == 0xFF)
        return;
    animate = game_is_playing();
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                !(entity->flags & MOBY_HIDDEN) && entity->oclass == MOBY_CLASS_SCENERY_SHIP &&
                entity->state == 1) {
                if (animate != 0) {
                    vars->glow_phase -= 0.1f;
                    if (vars->glow_phase <= -8.0f)
                        vars->glow_phase += 8.0f;
                }
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x605696FF, 0xC0, 0x17, vars->glow_size, vars->glow_size * 7.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* The same walk as scenery_ship_draw_group_glows, for the entities of kind 0xB15. */
void lamp_draw_group_glows_b(Moby *controller) {
    float bounds[4];
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    int animate;

    if (controller->group == 0xFF)
        return;
    animate = game_is_playing();
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                !(entity->flags & MOBY_HIDDEN) && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_3 &&
                entity->state == 1) {
                if (animate != 0) {
                    vars->glow_phase -= 0.1f;
                    if (vars->glow_phase <= -8.0f)
                        vars->glow_phase += 8.0f;
                }
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x605696FF, 0xC0, 0x17, vars->glow_size, vars->glow_size * 7.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Like lamp_draw_group_glows_a for kind 0x134B: one effect call, with the scale 2.1000001f
   (0x40066667, one above 2.1f). */
void lamp_draw_group_glows_c(Moby *controller) {
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    float bounds[4];
    int animate;

    if (controller->group == 0xFF)
        return;
    animate = game_is_playing();
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                (entity->flags & MOBY_HIDDEN) == 0 && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_9 &&
                entity->state == 1) {
                if (animate != 0) {
                    vars->glow_phase -= 0.1f;
                    if (vars->glow_phase <= -8.0f)
                        vars->glow_phase += 8.0f;
                }
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x60804040, 0x204090, 0x17, vars->glow_size * 0.3f, vars->glow_size * PER_SEC(126), vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Walk the object's group list: every entity of kind 0x127D in state 1 that is in view has its
   object's phase (+0x1C) stepped down by 0.1 (and up by 8 once it reaches -8), and gets one
   effect call. */
void part_draw_group_glows_a(Moby *controller) {
    float bounds[4];
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;

    if (controller->group == 0xFF)
        return;
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                !(entity->flags & MOBY_HIDDEN) && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_5 &&
                entity->state == 1) {
                vars->glow_phase -= 0.1f;
                if (vars->glow_phase <= -8.0f)
                    vars->glow_phase += 8.0f;
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x605696FF, 0xC0, 0x17, vars->glow_size * 0.4f, vars->glow_size * 4.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* The same walk as part_draw_group_glows_a, for the entities of kind 0x128B (the effect's second
   scale is 3 times the object's +0x78 instead of 4 times). */
void part_draw_group_glows_b(Moby *controller) {
    float bounds[4];
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;

    if (controller->group == 0xFF)
        return;
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                !(entity->flags & MOBY_HIDDEN) && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_6 &&
                entity->state == 1) {
                vars->glow_phase -= 0.1f;
                if (vars->glow_phase <= -8.0f)
                    vars->glow_phase += 8.0f;
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x605696FF, 0xC0, 0x17, vars->glow_size * 0.4f, vars->glow_size * 3.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Like lamp_draw_group_glows_a for kind 0x1290, without the flag word: the phase always advances
   and two effect calls follow, the second one at +0xC0 with both scales times 1.5. */
void part_draw_group_glows_double(Moby *controller) {
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    float bounds[4];
    float scaleA;
    float scaleB;

    if (controller->group == 0xFF)
        return;
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                (entity->flags & MOBY_HIDDEN) == 0 && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_7 &&
                entity->state == 1) {
                vars->glow_phase -= 0.1f;
                if (vars->glow_phase <= -8.0f)
                    vars->glow_phase += 8.0f;
                scaleA = vars->glow_size * 0.4f;
                scaleB = vars->glow_size * 3.0f;
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x60804020, 0xC00000, 0x17, scaleA, scaleB, vars->glow_phase);
                DrawOrientedQuadsAtPoints(entity, &vars->glow_points[2], 1, 0x60804020, 0xC00000, 0x17, scaleA * 1.5f, scaleB * 1.5f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Like lamp_draw_group_glows_a for kind 0x1340: one effect call whose first scale is the +0x78
   field itself and the second is seven times it. */
void part_draw_group_glows_c(Moby *controller) {
    unsigned short *idPtr;
    Moby *entity;
    GroupGlowVars *vars;
    float bounds[4];
    int animate;

    if (controller->group == 0xFF)
        return;
    animate = game_is_playing();
    idPtr = (unsigned short *)g_moby_group_lists_l02[controller->group];
    while (controller->group != 0xFF && controller->group <= g_moby_group_count_l02 && idPtr != 0 &&
           ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == (unsigned short *)g_moby_group_lists_l02[controller->group])) {
        entity = &g_moby_pool_start_l02[*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        vars = entity->pvars;
        if (entity->in_view != 0) {
            scale_vector(bounds, entity, 0.0009765625f);
            bounds[3] *= 1.1f;
            if (fast_bsphere_check(bounds, (float)vars->view_radius) != -1 &&
                (entity->flags & MOBY_HIDDEN) == 0 && entity->oclass == MOBY_CLASS_LAMP_CONTROLLER_8 &&
                entity->state == 1) {
                if (animate != 0) {
                    vars->glow_phase -= 0.1f;
                    if (vars->glow_phase <= -8.0f)
                        vars->glow_phase += 8.0f;
                }
                DrawOrientedQuadsAtPoints(entity, vars->glow_points, 2, 0x605696FF, 0xC0, 0x17, vars->glow_size, vars->glow_size * 7.0f, vars->glow_phase);
            }
        }
        idPtr++;
    }
}

/* Raise the byte field to eight when it is below. */
void moby_raise_state_to_eight(Moby *moby) {
    if (moby->state < 8) {
        moby->state = 8;
    }
}

/* Raise the byte field to eight when it is below. */
void moby_raise_state_to_eight_copy(Moby *moby) {
    if (moby->state < 8) {
        moby->state = 8;
    }
}

extern void moby_release_slots_retire(Moby *moby);

/* Puts the object into its final state and lets go of the child object it holds. */
void moby_finish_release_child(Moby *moby) {
    MobyFinishVars *vars;
    Moby *child;

    moby->state = 6;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    moby->collision = 0;
    vars = moby->pvars;
    ((unsigned char *)vars)[0xC8] = 1;
    ((unsigned char *)vars)[0xC9] = 0xFF;
    child = vars->child;
    if (child != 0) {
        if (child->oclass == MOBY_CLASS_NANOTECH_BALL) {
            moby_release_slots_retire(child);
            vars->child = 0;
        } else {
            vars->child = 0;
        }
    }
}

/* Raises the object's flag word, copies a context field in and dispatches on the
   two-byte kind code. */
extern u8 *moby_spawn_linked_child(void *, int);

/* Sets up a crate object and attaches the child object for its class. */
void nanotech_crate_init(Moby *moby) {
    NanotechCrateVars *vars;
    short classId;

    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    vars = moby->pvars;
    moby->collision = moby->pclass->collision;
    moby->state = 1;
    vars->unk_100 = 0;
    classId = moby->oclass;
    if (classId == MOBY_CLASS_NANOTECH_CRATE) {
        vars->child = moby_spawn_linked_child(moby, 0);
    } else if (classId == MOBY_CLASS_PURPLE_NANOTECH_CRATE) {
        vars->child = moby_spawn_linked_child(moby, 1);
    }
    moby->death_count = 0;
}

extern void DeleteMoby(void *e);
extern void *g_nanotech_ball_moby_l02 __attribute__((sda));

/* Release the eight slots behind the entity, then retire it. */
void moby_release_slots_retire(Moby *moby) {
    void **slot;
    int i;

    slot = (void **)(moby->pvars + 0x30);
    for (i = 7; i >= 0; i--) {
        if (slot[0] != 0) {
            part_kill(slot[0]);
            slot[0] = 0;
        }
        slot++;
    }
    if (g_nanotech_ball_moby_l02 == moby)
        moby->state = 4;
    else
        DeleteMoby(moby);
}
