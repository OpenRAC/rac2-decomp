#include "common.h"
#include "pvars/homing_projectile4467.h"
#include "pvars/space_debris.h"
#include "pvars/space_enemy_and.h"
#include "structs/moby.h"
#include "structs/camera_view.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern unsigned int follower_get_state(void *owner);
extern int moby_class_id_to_table_index(int class_id);
extern void *moby_get_motion_data(struct Moby *);

/* The gate's word at $gp-0x2B14 is a small index into a table of live sub-objects. */
extern int g_level_random_object_index __attribute__((sda));

extern char g_feltzin_challenge_state[];
extern char g_level_object_list[];


/* The reach table the object's id indexes, at $gp+0xB78. */
extern float g_shot_reach_table __attribute__((sda));

extern int g_current_map_index;


extern void SpawnSpaceProjectile(char *, int, int, float, int, float, float, float, int, int, int);


/* Returns 1 if the moby may act now: the challenge word at +0x2C is not 1, the moby has motion
   data that is not already busy, its class matches that of the current object-list entry, the
   challenge counter at +0xC is below the limit at +0x20, and follower_get_state reports neither 3 nor
   0xD for it. */
int moby_can_take_next_step(char *moby_arg)
{
    Moby *moby = moby_arg;
    char *motion = moby_get_motion_data(moby_arg);
    char *challenge_state = g_feltzin_challenge_state;
    int can_step = 1;

    if (*(int *)(challenge_state + 0x2C) == 1)
        return 0;
    if (motion == 0)
        return 0;
    if (moby->oclass != *(short *)(((char **)g_level_object_list)[g_level_random_object_index] + 0xAA))
        return 0;
    if (*(int *)(motion + 0x118) == 1)
        return 0;
    if (*(int *)(challenge_state + 0xC) >= *(int *)(challenge_state + 0x20))
        return 0;
    if (follower_get_state(moby) == 3)
        return 0;
    if (follower_get_state(moby) == 0xD)
        can_step = 0;
    return can_step;
}

/* Gives the object a random reach, three random angles and a random cone, and writes the
 * scaled results into its state. */
void moby_randomize_reach_and_angles(Moby *moby_arg)
{
    Moby *moby = moby_arg;
    SpaceDebrisVars *pvars = moby_arg->pvars;
    float value;
    float scale;
    float degrees_to_radians;
    float zero;
    float one;
    int kind_index;

    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    kind_index = moby_class_id_to_table_index(moby->oclass);
    zero = 0.0f;
    degrees_to_radians = 0.01745329424738884f;
    one = 1.0f;
    scale = moby->scale * *(float *)((char *)&g_shot_reach_table + 4 * kind_index);
    moby->scale = scale;
    value = math_random_angle();
    moby->rot[0] = value;
    value = math_random_angle();
    moby->rot[1] = value;
    value = math_random_angle();
    moby->rot[2] = value;
    value = math_random_float_range(zero, 0.5f) * degrees_to_radians;
    pvars->spin_x = value;
    value = math_random_float_range(zero, one) * degrees_to_radians;
    pvars->spin_y = value;
    value = math_random_float_range(zero, 2.0f) * degrees_to_radians;
    pvars->spin_z = value;
    pvars->life = one;
}

/* Spawns the object's effect once its guards clear, then runs the timer and marks the run.
 * The two words of the effect's parameters are the same in both calls, so the compiler
 * loads the constant once and copies it into the two argument registers. */
void moby_spawn_effect_once(Moby *moby)
{
    SpaceEnemyAndVars *pvars = moby->pvars;
    FlightMotion *motion;

    motion = moby_get_motion_data(moby);
    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (pvars->fire_delay != 0)
        return;
    if (moby->state == 1) {
        if (g_current_map_index == 0xF)
            SpawnSpaceProjectile(moby, 0x60008000, 1, 0.6f, 0, 2.0f, 1.0f, 1.0f, 0, -1, 0);
        else
            SpawnSpaceProjectile(moby, 0x60008000, 1, 1.0f, 0, 2.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (math_random_int_below(3) == 0)
        snd_play_from_class_bank(0, 0, moby, 0x957);
    pvars->fire_delay = 0x14;
}

extern void space_apply_hit_record(char *, char *);

extern CameraShake g_camera_l05_state;

/* When the camera is within the object's reach and the object is not class 0x956, passes the
 * camera position to space_apply_hit_record, calls snd_play_from_class_bank and starts a camera shake (weaker
 * and shorter for class 0x955). The shake stores are the same in both arms; cross-jumping
 * shares them after scheduling. */
void cam_shake_if_object_near(Moby *moby)
{
    float radius = *(float *)((char *)&g_shot_reach_table + 4 * moby_class_id_to_table_index(moby->oclass));

    if (fast_vec_dist(moby->position, g_camera_l05_state.position) <= radius && moby->oclass != 0x956) {
        space_apply_hit_record(moby, (char *)g_camera_l05_state.position);
        snd_play_from_class_bank(7, 0, moby, 0xFBF);
        if (moby->oclass == 0x955) {
            g_camera_l05_state.shake = 0.05f;
            g_camera_l05_state.shake_duration = 0x1E;
            g_camera_l05_state.shake_timer = 0;
        } else {
            g_camera_l05_state.shake = 0.15f;
            g_camera_l05_state.shake_duration = 0x3C;
            g_camera_l05_state.shake_timer = 0;
        }
    }
}

/* The twenty-four 0xB0-byte records at g_effect_records (the layout moby_start_movement_state.c uses). */
typedef struct {
    float f[38];
    int timer;
    char *owner;
    int active;
    int pad;
    int dying;
    int pad2;
} Record;

/* The hit record coll_process_hit submits (SubmitFlightStateHitRecord builds the same one). */

extern Record g_effect_records[24];
extern char g_projectile_target_pos[];
extern char g_projectile_pos_scratch[];
extern float g_homing_hit_value_b __attribute__((sda));
extern float g_homing_hit_value_a __attribute__((sda));
extern float g_homing_speed_alt __attribute__((sda));
extern float g_homing_speed_normal __attribute__((sda));

extern int CollLine(void *, void *, int, void *, int);
extern void space_debris_init_spin(void *, void *, int);
extern void record_animate_owned(char *);
extern void record_update_owned_effects(char *);
extern int coll_process_hit(void *, float, int, char *, void *);
extern int coll_test_point(void *, float, int, void *);
extern void SubmitFlightStateHitRecord(char *, char *, char *);

/* Moves the projectile along its velocity, slowing it and spinning its two angles. When its life
   runs out or it leaves the 2..1021 box it releases all twenty-four records, bursts and removes
   itself. Each time its second timer expires it throws a hit record towards a random point 21
   units away. On hitting the world it submits its hit record, bursts and removes itself. */
void homing_l05_projectile_update(Moby *moby)
{
    float previous_position[4];
    float target_point[4];
    HitInfo hit;
    HomingProjectile4467Vars *pvars = moby->pvars;
    float speed;
    int i;
    int hit_point_found;

    qcopy(previous_position, moby->position);
    FastVecAdd(moby->position, moby->position, pvars);
    speed = FastVecLength(pvars);
    if (pvars->is_fast)
        speed *= 0.986f;
    else
        speed *= 0.982f;
    vec_scale_to_length(pvars, pvars, speed);
    moby->rot[2] = FastAddRotations(moby->rot[2], 0.05f);
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.03f);

    if (fast_dec_word_timer(&pvars->life)) {
        for (i = 0; i < 24; i++)
            g_effect_records[i].owner = 0;
        space_explosion_allocate_slot(moby->position, 0, 0);
        DeleteMoby(moby);
        return;
    }
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
        moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
        moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
        for (i = 0; i < 24; i++)
            g_effect_records[i].owner = 0;
        space_explosion_allocate_slot(moby->position, 0, 0);
        DeleteMoby(moby);
        return;
    }

    if (fast_dec_word_timer((char *)pvars + 0x28)) {
        vec_build_spherical_offset(target_point, 21.0f, math_random_angle(), math_random_angle());
        FastVecAdd(target_point, target_point, moby->position);
        if (CollLine(moby->position, target_point, 0, moby, 0))
            qcopy(target_point, g_projectile_target_pos);
        space_debris_init_spin(moby, target_point, 1);
        record_animate_owned(moby);
        gfx_add_draw_callback_third(record_update_owned_effects, moby);

        hit.source = moby;
        hit.flags = 0x810000;
        if (pvars->is_fast)
            hit.damage = g_homing_hit_value_b;
        else
            hit.damage = g_homing_hit_value_a;
        hit.has_push = 1;
        qcopy(hit.push.f, pvars);
        vec_scale_to_length(hit.push.f, hit.push.f, 1.0f);
        hit.kind = 3;
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.strength = 2;
        hit.source_class = (u16)moby->oclass;
        if (pvars->is_fast)
            speed = g_homing_speed_alt;
        else
            speed = g_homing_speed_normal;
        coll_process_hit(moby->position, speed, 1, pvars->owner, &hit);
    }

    if (GetCollHitMaterial() != 6) {
        hit_point_found = 0;
        if (coll_test_point(moby->position, 1.0f, 16, pvars->owner)) {
            hit_point_found = 1;
            qcopy(moby->position, g_projectile_pos_scratch);
        }
        if (hit_point_found || CollLine(previous_position, moby->position, 16, pvars->owner, 0)) {
            qcopy(moby->position, g_projectile_target_pos);
            SubmitFlightStateHitRecord(moby, pvars, moby->position);
            if (pvars->is_fast)
                part_spawn_shockwave_burst(moby->position, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
            space_explosion_allocate_slot(moby->position, 0, 0);
            DeleteMoby(moby);
        }
    }
}
