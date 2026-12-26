#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/gorn_ship.h"
#include "structs/vector.h"

extern char *g_path_l15_table[];
extern char *moby_get_motion_data(unsigned char *);
extern int fast_dec_word_timer(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void follower_set_push_vector(void *, void *);
extern int FloatToInt(float);
extern void FastVecCross(void *, void *, void *);
extern int PlayMobySound(int, int, void *);
extern char *g_moby_base __attribute__((sda));
typedef struct GornOwner {
    char pad00[0x11C];
    int flag11C;
    char *target;
    char pad124[0xC];
    int timer;
} GornOwner;
extern char g_ship_route_points[];
extern char *g_line_hit_result[];
extern int g_gorn_ship_part_joints[] SDATA(D_L15_001B17B0);
extern SoundVoices g_sound_state;
extern char *SpawnFreeLevelObjectById(int, int);
extern int moby_process_collision_hit(void *, int, int, int);
extern int follower_has_reached_target(void *);
extern void follower_set_state(void *, int);
extern void moby_update_movement_state(void *);
extern int fast_bsphere_check(void *, float);
extern int CollLine(void *, void *, int, void *, int);
extern void snd_stop_voice(int);
extern void mat_get_euler_angles(void *, void *);
/* Returns a pointer (src/levels/shared/particles/part_reset_emitter_slot_effect.c); this caller ignores it, but the
   call must still set $v0 for local-alloc to give the joint-table base $v0. */
extern char *part_spawn_shockwave_burst(void *, int, int, float, int, int, int, int, int, int, int, int);
extern void gorn_ship_aim_parts(char *);
extern void gorn_path_mover_fire_shots(char *);
extern void part_l15_spawn_exhaust(void *);
extern void SpawnLinkedPart(void *, int);
extern void gorn_ship_spawn_damage_effects(void *);

/* Updates the Gorn enemy ship while it flies its route: fires shots, reacts to hits and shows damage as it loses parts. */
void gorn_ship_update_flight(Moby *object, int flag) {
    float up[4], point[4], matrix[16];
    GornShipVars *vars = object->pvars;
    GornOwner *owner;
    char *shot, *shot_vars, *route, *entry;
    int i, j, route_index, parts_left, sound;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    owner = (GornOwner *)moby_get_motion_data((unsigned char *)object);
    owner->flag11C = 1;
    owner->target = g_moby_base + (vars->linked_moby << 8);
    if (fast_dec_word_timer(&vars->timer_444)) {
        vars->timer_444 = 300;
        for (i = vars->gun_side * 3; i < vars->gun_side * 3 + 3; i++) {
            qcopy_nc(point, g_ship_route_points + i * 16);
            matrix_mul_vec3(point, point, object->rot_rows);
            FastVecAdd(point, point, object->position);
            shot = SpawnFreeLevelObjectById(0x957 /* moby class 2391 */, 1);
            if (shot) {
                shot_vars = (char *)moby_get_motion_data((unsigned char *)shot);
                qcopy_nc(shot + 0x10, point);
                vec_scale_to_length(shot + 0xC0, object->rot_rows[1], vars->gun_side ? -1.0f : 1.0f);
                qcopy_nc(shot_vars + 0x90, shot + 0xC0);
                FastVecCross(shot + 0xD0, shot + 0xC0, up);
                vec_scale_to_length(shot + 0xD0, shot + 0xD0, 1.0f);
                FastVecCross(shot + 0xE0, shot + 0xD0, shot + 0xC0);
                FastVecScale(shot_vars + 0x60, shot + 0xC0, 10.0f);
                FastVecAdd(shot_vars + 0x60, shot + 0x10, shot_vars + 0x60);
                *(int *)(shot_vars + 0x130) = 500;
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
    route = g_path_l15_table[vars->path];
    if (follower_has_reached_target(object)) {
        route_index = vars->route_index;
        vars->route_index = route_index + 1;
        follower_set_push_vector(object, route + 16 + route_index * 16);
        owner->timer = 2000000;
        if (vars->route_index >= *(int *)route) vars->route_index = 0;
    }
    follower_set_state(object, 2);
    moby_update_movement_state(object);
    qcopy_nc(point, object->position);
    point[3] = object->bsphere[3] * 0.0009765599970705807f;
    if (fast_bsphere_check(point, 100.0f) != -1 &&
        CollLine(object->position, owner->target + 0x10, 0, object, 0) &&
        g_line_hit_result[0] && *(short *)(g_line_hit_result[0] + 0xAA) == *(short *)(owner->target + 0xAA))
        gorn_path_mover_fire_shots(object);
    if (fast_bsphere_check(point, 192.0f) != -1 && (unsigned char)(s8)object->state != 2)
        part_l15_spawn_exhaust(object);
    if (!flag && moby_process_collision_hit(object, 1, 1, 1)) {
        object->state = 6;
        PlayMobySound(1, 0, object);
        sound = vars->sound;
        if (sound != -1) {
            entry = VOICE_ROW(sound);
            if ((char *)((VoicePoolRow *)entry)->voice.moby == object && ((VoicePoolRow *)entry)->voice.state) snd_stop_voice(sound);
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
            parts_left = FloatToInt(vars->info.health * 0.02f);
            if (parts_left < 7 && parts_left != vars->parts_left) {
                part_spawn_shockwave_burst(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-parts_left], matrix);
                part_spawn_shockwave_burst(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                SpawnLinkedPart(object, parts_left-1);
            }
            gorn_ship_spawn_damage_effects(object);
            vars->parts_left = parts_left;
            if (parts_left > 0) object->parts_left = (1 << (parts_left-1)) - 1;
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
            parts_left = FloatToInt(vars->info.health * 0.08f);
            if (parts_left < 7 && parts_left != vars->parts_left) {
                part_spawn_shockwave_burst(object->position, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                moby_transform_joint_to_world(object, g_gorn_ship_part_joints[7-parts_left], matrix);
                part_spawn_shockwave_burst(matrix, 0, 50, 2.5f, 30, 30, 30, 40, 1, 1, 0, 0);
                SpawnLinkedPart(object, parts_left-1);
            }
            gorn_ship_spawn_damage_effects(object);
            vars->parts_left = parts_left;
            if (parts_left > 0) object->parts_left = (1 << (parts_left-1)) - 1;
            else object->parts_left = 0;
        }
    }
}
