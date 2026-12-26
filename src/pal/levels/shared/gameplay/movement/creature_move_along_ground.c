#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"

#include "structs/vector.h"
#include "structs/collision.h"
extern unsigned int ref_L13_004095F8_00(unsigned int);
extern void ref_L13_004095F8_01(char *, char *, int);
extern void moby_rotate_away_from_dir(void *, void *, void *);
extern void moby_follow_platform(char *, char *);
extern void moby_probe_ground(char *, char *);
extern void creature_compute_motion_pal(char *, char *, void *, VecQuad *, void *, void *, char *);
extern void creature_push_from_walls(char *, char *, void *, void *, char *);
extern void creature_resolve_ground_coll(char *, char *, char *, char *, char *);
extern int g_game_l13_frame_counter MACRO_ADDR;
extern CollisionHit g_collision_l13_result;

/* 0x40 inverse basis, 0x30 rotation and complete 16-byte vectors correspond
 * to the extents read/written by the current helper implementations. The two
 * reserved vector arguments are forwarded but never dereferenced by either
 * helper; they are not read before initialization or cleared artificially. */
int creature_move_along_ground_pal(Moby *object, char *target)
{
    float difference[4];
    float inverse[4][4];
    float normal[4];
    float rotation[3][4];
    float previous[4];
    float reserved0[4], reserved1[4];
    float start[4], end[4];
    char *transform;
    MoveController *data = (char *)ref_L13_004095F8_00((unsigned int)object);
    if (!data) return 8;
    if (g_game_l13_frame_counter == data->last_frame) return data->result;
    FastVecSub(difference, target, object->position);
    transform = (char *)inverse;
    matrix_from_basis_rows(transform, object->rot_rows);
    ref_L13_004095F8_01(object, (char *)normal, 0);
    moby_rotate_away_from_dir(object->rot_rows, normal, rotation);
    matrix_mul_vec3(data->velocity, data->velocity, rotation);
    data->last_result = data->result;
    data->result = 0;
    moby_follow_platform(object, data);
    qcopy(previous, object->position);
    if (g_game_l13_frame_counter - data->last_frame >= 2 || !data->last_frame) {
        moby_probe_ground(object, data);
        *(int *)((char *)data + 0xb4) = 0;
        data->inner_flags |= -3;
        ((unsigned char *)data)[0xea] = 255;
        qzero(data->velocity);
    }
    data->last_frame = g_game_l13_frame_counter;
    creature_compute_motion_pal(object, data, target, (VecQuad *)difference, reserved0, reserved1, transform);
    creature_push_from_walls(object, data, previous, reserved1, transform);
    creature_resolve_ground_coll(object, data, target, (char *)previous, transform);
    vec_scale_to_length(start, object->rot_rows[2], 0.1f);
    vec_scale_to_length(end, object->rot_rows[2], -3.0f);
    FastVecAdd(start, start, object->position);
    FastVecAdd(end, end, object->position);
    if (CollLine(start, end, 2, object, 0)) qcopy(object->position, g_collision_l13_result.point.i);
    return data->result;
}


typedef struct {
    char pad0[0xC4];
    char *path;
    short cur;
    short goal;
} Walk;
extern Walk *ref_L13_00409840_00(char *);
extern int creature_move_along_ground_pal(Moby *, char *);
extern int g_current_map_index __attribute__((section(".sdata")));

/* Moves a creature along a path of waypoints toward its goal node, stepping the current node
 * once it is within half a unit of it; returns 1 when the goal is reached (PAL). */
int AdvancePathWaypoint_pal(Moby *moby, char *path)
{
    Walk *walk = ref_L13_00409840_00(moby);

    if (walk == 0)
        return 0;
    if (path != walk->path)
        path_set_follower_nodes(moby, path, -1, 0);
    if (g_current_map_index == 0x45) {
        creature_move_along_ground_pal(moby, path + (walk->cur * 16 + 0x10));
        if (vec_distance_xy(moby->position, path + (walk->cur * 16 + 0x10)) <= 0.5f) {
            if (walk->goal == walk->cur)
                return 1;
            if (walk->goal < walk->cur)
                walk->cur = walk->cur - 1;
            else
                walk->cur = walk->cur + 1;
        }
    } else {
        creature_move_along_ground_pal(moby, path + (walk->goal * 16 + 0x10));
        if (vec_distance_xy(moby->position, path + (walk->goal * 16 + 0x10)) <= 0.5f) {
            if (walk->goal == walk->cur)
                return 1;
            if (walk->goal < walk->cur)
                walk->cur = walk->cur - 1;
            else
                walk->cur = walk->cur + 1;
        }
    }
    return 0;
}
