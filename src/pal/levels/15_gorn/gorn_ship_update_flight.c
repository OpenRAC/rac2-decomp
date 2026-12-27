#include "common.h"
#include "moby_classes.h"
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
    Moby *target;
    char pad124[0xC];
    int timer;
} GornOwner;
extern char g_ship_route_points[];
extern CollisionHit g_collision_hit_l15;
extern int g_gorn_ship_part_joints[] SDATA(D_L15_001B17B0);
extern char *space_spawn_enemy_pal(int, int);
extern void follower_update_l05_pal(void *);
extern char *moby_spawn_large_explosion_pal(void *, int, int, float, int, int, int, int, int, int, int, int);
extern void gorn_ship_aim_parts(char *);
extern void gorn_ship_fire_double_shot_pal(char *);
extern void gorn_ship_spawn_exhaust_particles_pal(void *);
extern void gorn_spawn_linked_part_pal(void *, int);
extern void gorn_ship_spawn_damage_effects(void *);

/* Updates the Gorn enemy ship while it flies its route: fires shots, reacts to hits and shows damage as it loses parts. (PAL: 50 Hz timings) */
void gorn_ship_update_flight_pal(Moby *object, int flag) {
    float up[4], point[4], matrix[16];
    GornShipVars *vars = object->pvars;
    FlightMotion *owner;
    FlightMotion *shot_vars;
    LevelPath *route;
    VoicePoolRow *entry;
    Moby *shot;
    int i, j, next_index, damage_level, sound;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    owner = (GornOwner *)moby_get_flight_motion(object);
    owner->wants_side_offset = 1;
    owner->target = &g_moby_pool_start_l15[vars->linked_moby];
    if (fast_dec_word_timer(&vars->timer_444)) {
        vars->timer_444 = 250;
        for (i = vars->gun_side * 3; i < vars->gun_side * 3 + 3; i++) {
            qcopy_nc(point, g_ship_route_points + i * 16);
            matrix_mul_vec3(point, point, object->rot_rows);
            FastVecAdd(point, point, object->position);
            shot = space_spawn_enemy_pal(MOBY_CLASS_SPACE_ENEMY, 1);
            if (shot) {
                shot_vars = moby_get_flight_motion(shot);
                qcopy_nc(shot->position, point);
                vec_scale_to_length(shot->rot_rows, object->rot_rows[1], vars->gun_side ? -1.0f : 1.0f);
                qcopy_nc(shot_vars->velocity, shot->rot_rows);
                FastVecCross(shot->rot_rows[1], shot->rot_rows, up);
                vec_scale_to_length(shot->rot_rows[1], shot->rot_rows[1], 1.0f);
                FastVecCross(shot->rot_rows[2], shot->rot_rows[1], shot->rot_rows);
                FastVecScale(shot_vars->goal, shot->rot_rows, 10.0f);
                FastVecAdd(shot_vars->goal, shot->position, shot_vars->goal);
                shot_vars->state_timer = 417;
            }
        }
        vars->gun_side ^= 1;
    }
    if (vars->is_leaving) {
        for (j = 0; j < 6; j++) {
            qcopy_nc(point, g_ship_route_points + j * 16);
            matrix_mul_vec3(point, point, object->rot_rows);
            FastVecAdd(point, point, object->position);
        }
    }
    gorn_ship_aim_parts(object);
    route = g_paths_l15[vars->path];
    if (follower_has_reached_target(object)) {
        next_index = vars->route_index;
        vars->route_index = next_index + 1;
        follower_set_push_vector(object, &route->points[next_index]);
        owner->state_timer = 1666667;
        if (vars->route_index >= route->count) vars->route_index = 0;
    }
    follower_set_state(object, 2);
    follower_update_l05_pal(object);
    qcopy_nc(point, object->position);
    point[3] = object->bsphere[3] * 0.00097656f;
    if (fast_bsphere_check(point, 100.0f) != -1 &&
        CollLine(object->position, owner->target->position, 0, object, 0) &&
        (char *)g_collision_hit_l15.moby && g_collision_hit_l15.moby->oclass == owner->target->oclass)
        gorn_ship_fire_double_shot_pal(object);
    if (fast_bsphere_check(point, 192.0f) != -1 && (unsigned char)(s8)object->state != 2)
        gorn_ship_spawn_exhaust_particles_pal(object);
    if (!flag && moby_process_collision_hit(object, 1, 1, 1)) {
        object->state = 6;
        PlayMobySound(1, 0, object);
        sound = vars->sound;
        if (sound != -1) {
            entry = VOICE_ROW(sound);
            if ((char *)entry->voice.moby == object && entry->voice.state) snd_stop_voice(sound);
        }
        vars->sound = -1;
        qcopy_nc(matrix, object->rot_rows);
        qcopy_nc(matrix + 4, object->rot_rows[1]);
        qcopy_nc(matrix + 8, object->rot_rows[2]);
        mat_get_euler_angles(matrix, vars->angles);
    }
    if ((unsigned char)(s8)object->state == 4) {
        if (vars->info.health <= 400.0f) {
            vars->unk_268 = 0;
            if (!vars->is_silent) {
                PlayMobySound(4, 0, object);
                vars->is_silent = 1;
            }
            damage_level = FloatToInt(vars->info.health * 0.02f);
            if (damage_level < 7 && damage_level != vars->parts_left) {
                moby_spawn_large_explosion_pal(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-damage_level], matrix);
                moby_spawn_large_explosion_pal(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                gorn_spawn_linked_part_pal(object, damage_level-1);
            }
            gorn_ship_spawn_damage_effects(object);
            vars->parts_left = damage_level;
            if (damage_level > 0) object->parts_left = (1 << (damage_level-1)) - 1;
            else object->parts_left = 0;
        }
    }
    else {
        if (vars->info.health <= 100.0f) {
            vars->unk_268 = 0;
            if (!vars->is_silent) {
                PlayMobySound(4, 0, object);
                vars->is_silent = 1;
            }
            damage_level = FloatToInt(vars->info.health * 0.08f);
            if (damage_level < 7 && damage_level != vars->parts_left) {
                moby_spawn_large_explosion_pal(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-damage_level], matrix);
                moby_spawn_large_explosion_pal(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                gorn_spawn_linked_part_pal(object, damage_level-1);
            }
            gorn_ship_spawn_damage_effects(object);
            vars->parts_left = damage_level;
            if (damage_level > 0) object->parts_left = (1 << (damage_level-1)) - 1;
            else object->parts_left = 0;
        }
    }
}
