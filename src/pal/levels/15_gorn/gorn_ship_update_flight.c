#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/gorn_ship.h"
#include "structs/vector.h"
#include "structs/flight_motion.h"
extern LevelPath *g_paths_l15[];
extern Moby *g_moby_pool_start_l15 __attribute__((sda));
typedef struct GornOwner {
    char pad00[0x11C];
    int flag11C;
    char *target;
    char pad124[0xC];
    int timer;
} GornOwner;
extern char g_ship_route_points[];
extern CollisionHit g_collision_hit_l15;
extern int g_gorn_ship_part_joints[] SDATA(D_L15_001B17B0);
extern char *SpawnFreeLevelObjectById_pal(int, int);
extern void follower_l05_update_pal(void *);
extern char *moby_spawn_large_explosion_pal(void *, int, int, float, int, int, int, int, int, int, int, int);
extern void gorn_ship_aim_parts(char *);
extern void gorn_ship_fire_double_shot_pal(char *);
extern void gorn_ship_spawn_exhaust_particles_pal(void *);
extern void gorn_spawn_linked_part_pal(void *, int);
extern void gorn_ship_spawn_damage_effects(void *);

/* Updates the Gorn enemy ship while it flies its route: fires shots, reacts to hits and shows damage as it loses parts. (PAL: 50 Hz timings) */
void gorn_ship_update_flight_pal(Moby *object, int flag) {
    float up_vec[4], point[4], matrix[16];
    GornShipVars *state = object->pvars;
    FlightMotion *owner;
    FlightMotion *spawn_motion;
    LevelPath *route;
    VoicePoolRow *entry;
    Moby *spawn;
    int i, j, next_index, damage_level, sound;
    *(VecQuad *)up_vec = 0;
    up_vec[2] = 1.0f;
    owner = (GornOwner *)moby_get_motion_data(object);
    owner->wants_side_offset = 1;
    owner->target = &g_moby_pool_start_l15[state->linked_moby];
    if (fast_dec_word_timer(&state->timer_444)) {
        state->timer_444 = 250;
        for (i = state->gun_side * 3; i < state->gun_side * 3 + 3; i++) {
            qcopy_nc(point, g_ship_route_points + i * 16);
            matrix_mul_vec3(point, point, object->rot_rows);
            FastVecAdd(point, point, object->position);
            spawn = SpawnFreeLevelObjectById_pal(0x957, 1);
            if (spawn) {
                spawn_motion = moby_get_motion_data(spawn);
                qcopy_nc(spawn->position, point);
                vec_scale_to_length(spawn->rot_rows, object->rot_rows[1], state->gun_side ? -1.0f : 1.0f);
                qcopy_nc(spawn_motion->velocity, spawn->rot_rows);
                FastVecCross(spawn->rot_rows[1], spawn->rot_rows, up_vec);
                vec_scale_to_length(spawn->rot_rows[1], spawn->rot_rows[1], 1.0f);
                FastVecCross(spawn->rot_rows[2], spawn->rot_rows[1], spawn->rot_rows);
                FastVecScale(spawn_motion->goal, spawn->rot_rows, 10.0f);
                FastVecAdd(spawn_motion->goal, spawn->position, spawn_motion->goal);
                spawn_motion->state_timer = 417;
            }
        }
        state->gun_side ^= 1;
    }
    if (state->is_leaving) {
        for (j = 0; j < 6; j++) {
            qcopy_nc(point, g_ship_route_points + j * 16);
            matrix_mul_vec3(point, point, object->rot_rows);
            FastVecAdd(point, point, object->position);
        }
    }
    gorn_ship_aim_parts(object);
    route = g_paths_l15[state->path];
    if (follower_has_reached_target(object)) {
        next_index = state->route_index;
        state->route_index = next_index + 1;
        follower_set_push_vector(object, &route->points[next_index]);
        owner->state_timer = 1666667;
        if (state->route_index >= route->count) state->route_index = 0;
    }
    follower_set_state(object, 2);
    follower_l05_update_pal(object);
    qcopy_nc(point, object->position);
    point[3] = object->bsphere[3] * 0.00097656f;
    if (fast_bsphere_check(point, 100.0f) != -1 &&
        CollLine(object->position, (char *)owner->target + 0x10, 0, object, 0) &&
        (char *)g_collision_hit_l15.moby && *(short *)((char *)g_collision_hit_l15.moby + 0xAA) == *(short *)((char *)owner->target + 0xAA))
        gorn_ship_fire_double_shot_pal(object);
    if (fast_bsphere_check(point, 192.0f) != -1 && (unsigned char)(s8)object->state != 2)
        gorn_ship_spawn_exhaust_particles_pal(object);
    if (!flag && moby_process_collision_hit(object, 1, 1, 1)) {
        object->state = 6;
        PlayMobySound(1, 0, object);
        sound = state->sound;
        if (sound != -1) {
            entry = VOICE_ROW(sound);
            if ((char *)entry->voice.moby == object && entry->voice.state) snd_stop_voice(sound);
        }
        state->sound = -1;
        qcopy_nc(matrix, object->rot_rows);
        qcopy_nc(matrix + 4, object->rot_rows[1]);
        qcopy_nc(matrix + 8, object->rot_rows[2]);
        mat_get_euler_angles(matrix, state->angles);
    }
    if ((unsigned char)(s8)object->state == 4) {
        if (state->info.health <= 400.0f) {
            state->unk_268 = 0;
            if (!state->is_silent) {
                PlayMobySound(4, 0, object);
                state->is_silent = 1;
            }
            damage_level = FloatToInt(state->info.health * 0.02f);
            if (damage_level < 7 && damage_level != state->parts_left) {
                moby_spawn_large_explosion_pal(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-damage_level], matrix);
                moby_spawn_large_explosion_pal(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                gorn_spawn_linked_part_pal(object, damage_level-1);
            }
            gorn_ship_spawn_damage_effects(object);
            state->parts_left = damage_level;
            if (damage_level > 0) object->parts_left = (1 << (damage_level-1)) - 1;
            else object->parts_left = 0;
        }
    }
    else {
        if (state->info.health <= 100.0f) {
            state->unk_268 = 0;
            if (!state->is_silent) {
                PlayMobySound(4, 0, object);
                state->is_silent = 1;
            }
            damage_level = FloatToInt(state->info.health * 0.08f);
            if (damage_level < 7 && damage_level != state->parts_left) {
                moby_spawn_large_explosion_pal(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-damage_level], matrix);
                moby_spawn_large_explosion_pal(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                gorn_spawn_linked_part_pal(object, damage_level-1);
            }
            gorn_ship_spawn_damage_effects(object);
            state->parts_left = damage_level;
            if (damage_level > 0) object->parts_left = (1 << (damage_level-1)) - 1;
            else object->parts_left = 0;
        }
    }
}
