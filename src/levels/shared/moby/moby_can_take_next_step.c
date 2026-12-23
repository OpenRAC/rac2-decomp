#include "common.h"

/* The gate's word at $gp-0x2B14 is a small index into a table of live sub-objects. */
extern int g_level_random_object_index __attribute__((sda));

extern char g_feltzin_challenge_state[];
extern char g_level_object_list[];

extern char *func_379CA0(char *object);
extern int func_37CDB0(char *object);

extern int moby_class_id_to_table_index(int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);

/* The reach table the object's id indexes, at $gp+0xB78. */
extern float g_shot_reach_table __attribute__((sda));

extern int g_current_map_index;

extern char *moby_get_motion_data(char *object);

extern void SpawnSpaceProjectile(char *, int, int, int, float, float, float, float, int, int, int);

extern int math_random_int_below(int);

extern int snd_play_from_class_bank(int, int, char *, int);

/* Returns 1 if the moby may act now: the challenge word at +0x2C is not 1, the moby has motion
   data that is not already busy, its class matches that of the current object-list entry, the
   challenge counter at +0xC is below the limit at +0x20, and func_37CDB0 reports neither 3 nor
   0xD for it. */
int moby_can_take_next_step(char *moby_arg)
{
    char *moby = moby_arg;
    char *motion = func_379CA0(moby_arg);
    char *challenge_state = g_feltzin_challenge_state;
    int can_step = 1;

    if (*(int *)(challenge_state + 0x2C) == 1)
        return 0;
    if (motion == 0)
        return 0;
    if (*(short *)(moby + 0xAA) != *(short *)(((char **)g_level_object_list)[g_level_random_object_index] + 0xAA))
        return 0;
    if (*(int *)(motion + 0x118) == 1)
        return 0;
    if (*(int *)(challenge_state + 0xC) >= *(int *)(challenge_state + 0x20))
        return 0;
    if (func_37CDB0(moby) == 3)
        return 0;
    if (func_37CDB0(moby) == 0xD)
        can_step = 0;
    return can_step;
}

/* Gives the object a random reach, three random angles and a random cone, and writes the
 * scaled results into its state. */
void moby_randomize_reach_and_angles(char *moby_arg)
{
    char *moby = moby_arg;
    char *pvars = *(char **)(moby_arg + 0x68);
    float value;
    float scale;
    float degrees_to_radians;
    float zero;
    float one;
    int kind_index;

    *(unsigned char *)(moby + 0x30) = 0xFF;
    *(unsigned short *)(moby + 0x32) = 0x1FF;
    kind_index = moby_class_id_to_table_index(*(short *)(moby + 0xAA));
    zero = 0.0f;
    degrees_to_radians = 0.01745329424738884f;
    one = 1.0f;
    scale = *(float *)(moby + 0x2C) * *(float *)((char *)&g_shot_reach_table + 4 * kind_index);
    *(float *)(moby + 0x2C) = scale;
    value = math_random_angle();
    *(float *)(moby + 0xF0) = value;
    value = math_random_angle();
    *(float *)(moby + 0xF4) = value;
    value = math_random_angle();
    *(float *)(moby + 0xF8) = value;
    value = math_random_float_range(zero, 0.5f) * degrees_to_radians;
    *(float *)(pvars + 0x0) = value;
    value = math_random_float_range(zero, one) * degrees_to_radians;
    *(float *)(pvars + 0x4) = value;
    value = math_random_float_range(zero, 2.0f) * degrees_to_radians;
    *(float *)(pvars + 0x8) = value;
    *(float *)(pvars + 0xC) = one;
}

/* Spawns the object's effect once its guards clear, then runs the timer and marks the run.
 * The two words of the effect's parameters are the same in both calls, so the compiler
 * loads the constant once and copies it into the two argument registers. */
void moby_spawn_effect_once(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    char *motion;

    motion = moby_get_motion_data(moby);
    if (motion == 0)
        return;
    if (*(int *)(motion + 0x120) == 0)
        return;
    if (*(int *)(pvars + 0x1B8) != 0)
        return;
    if (*(unsigned char *)(moby + 0x20) == 1) {
        if (g_current_map_index == 0xF)
            SpawnSpaceProjectile(moby, 0x60008000, 1, 0, 0.6f, 2.0f, 1.0f, 1.0f, 0, -1, 0);
        else
            SpawnSpaceProjectile(moby, 0x60008000, 1, 0, 1.0f, 2.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (math_random_int_below(3) == 0)
        snd_play_from_class_bank(0, 0, moby, 0x957);
    *(int *)(pvars + 0x1B8) = 0x14;
}

extern void space_apply_hit_record(char *, char *);
extern float fast_vec_dist(void *, void *);

typedef struct {
    char pad000[0x140];
    float f140[4];
    char pad150[0x10];
    float f160;
    int f164;
    int f168;
    int f16C;
} ShakeCamera;
extern ShakeCamera g_hero_l05_state;

/* When the camera is within the object's reach and the object is not class 0x956, passes the
 * camera position to func_L05_003CFB90, calls func_002E5DA0 and starts a camera shake (weaker
 * and shorter for class 0x955). The shake stores are the same in both arms; cross-jumping
 * shares them after scheduling. */
void cam_shake_if_object_near(char *moby)
{
    float radius = *(float *)((char *)&g_shot_reach_table + 4 * moby_class_id_to_table_index(*(short *)(moby + 0xAA)));

    if (fast_vec_dist(moby + 0x10, g_hero_l05_state.f140) <= radius && *(short *)(moby + 0xAA) != 0x956) {
        space_apply_hit_record(moby, (char *)g_hero_l05_state.f140);
        snd_play_from_class_bank(7, 0, moby, 0xFBF);
        if (*(short *)(moby + 0xAA) == 0x955) {
            g_hero_l05_state.f160 = 0.05f;
            g_hero_l05_state.f168 = 0x1E;
            g_hero_l05_state.f16C = 0;
        } else {
            g_hero_l05_state.f160 = 0.15f;
            g_hero_l05_state.f168 = 0x3C;
            g_hero_l05_state.f16C = 0;
        }
    }
}

/* The twenty-four 0xB0-byte records at D_L05_00233560 (the layout L05_0037B6D0.c uses). */
typedef struct {
    float f[38];
    int timer;
    char *owner;
    int active;
    int pad;
    int dying;
    int pad2;
} Record;

/* The hit record func_00277F48 submits (func_L05_00397F48 builds the same one). */
typedef struct {
    float v[4];
    char *owner;
    int flags;
    unsigned char kind;
    unsigned char mode;
    unsigned short id;
    float value;
    int one;
} ProjectileHitRecord;

extern Record g_effect_records[24];
extern char g_projectile_target_pos[];
extern char g_projectile_pos_scratch[];
extern float g_homing_hit_value_b __attribute__((sda));
extern float g_homing_hit_value_a __attribute__((sda));
extern float g_homing_speed_alt __attribute__((sda));
extern float g_homing_speed_normal __attribute__((sda));

extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastAddRotations(float, float);
extern int math_fast_float_d(void *);
extern unsigned char *space_explosion_allocate_slot(void *, int, int);
extern void moby_mark_spawned(void *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void space_debris_init_spin(void *, void *, int);
extern void record_animate_owned(char *);
extern void record_update_owned_effects(char *);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern int coll_process_hit(void *, float, int, char *, void *);
extern int GetCollHitMaterial(void);
extern int coll_test_point(void *, float, int, void *);
extern void SubmitFlightStateHitRecord(char *, char *, char *);
extern char *part_spawn_shockwave_burst(char *, int, int, int, int, int, int, int, int, int, int, float);

/* Moves the projectile along its velocity, slowing it and spinning its two angles. When its life
   runs out or it leaves the 2..1021 box it releases all twenty-four records, bursts and removes
   itself. Each time its second timer expires it throws a hit record towards a random point 21
   units away. On hitting the world it submits its hit record, bursts and removes itself. */
void homing_l05_projectile_update(char *moby)
{
    float previous_position[4];
    float target_point[4];
    ProjectileHitRecord hit;
    char *pvars = *(char **)(moby + 0x68);
    float speed;
    int i;
    int hit_point_found;

    qcopy(previous_position, moby + 0x10);
    FastVecAdd(moby + 0x10, moby + 0x10, pvars);
    speed = FastVecLength(pvars);
    if (*(int *)(pvars + 0x24))
        speed *= 0.986f;
    else
        speed *= 0.982f;
    vec_scale_to_length(pvars, pvars, speed);
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8), 0.05f);
    *(float *)(moby + 0xF4) = FastAddRotations(*(float *)(moby + 0xF4), 0.03f);

    if (math_fast_float_d(pvars + 0x18)) {
        for (i = 0; i < 24; i++)
            g_effect_records[i].owner = 0;
        space_explosion_allocate_slot(moby + 0x10, 0, 0);
        moby_mark_spawned(moby);
        return;
    }
    if (*(float *)(moby + 0x10) < 2.0f || *(float *)(moby + 0x10) > 1021.0f ||
        *(float *)(moby + 0x14) < 2.0f || *(float *)(moby + 0x14) > 1021.0f ||
        *(float *)(moby + 0x18) < 2.0f || *(float *)(moby + 0x18) > 1021.0f) {
        for (i = 0; i < 24; i++)
            g_effect_records[i].owner = 0;
        space_explosion_allocate_slot(moby + 0x10, 0, 0);
        moby_mark_spawned(moby);
        return;
    }

    if (math_fast_float_d(pvars + 0x28)) {
        vec_build_spherical_offset(target_point, 21.0f, math_random_angle(), math_random_angle());
        FastVecAdd(target_point, target_point, moby + 0x10);
        if (CollLine(moby + 0x10, target_point, 0, moby, 0))
            qcopy(target_point, g_projectile_target_pos);
        space_debris_init_spin(moby, target_point, 1);
        record_animate_owned(moby);
        gfx_add_draw_callback_third(record_update_owned_effects, moby);

        hit.owner = moby;
        hit.flags = 0x810000;
        if (*(int *)(pvars + 0x24))
            hit.value = g_homing_hit_value_b;
        else
            hit.value = g_homing_hit_value_a;
        hit.one = 1;
        qcopy(hit.v, pvars);
        vec_scale_to_length(hit.v, hit.v, 1.0f);
        hit.kind = 3;
        hit.v[3] = 5627.925f;
        hit.mode = 2;
        hit.id = *(unsigned short *)(moby + 0xAA);
        if (*(int *)(pvars + 0x24))
            speed = g_homing_speed_alt;
        else
            speed = g_homing_speed_normal;
        coll_process_hit(moby + 0x10, speed, 1, *(char **)(pvars + 0x20), &hit);
    }

    if (GetCollHitMaterial() != 6) {
        hit_point_found = 0;
        if (coll_test_point(moby + 0x10, 1.0f, 16, *(void **)(pvars + 0x20))) {
            hit_point_found = 1;
            qcopy(moby + 0x10, g_projectile_pos_scratch);
        }
        if (hit_point_found || CollLine(previous_position, moby + 0x10, 16, *(void **)(pvars + 0x20), 0)) {
            qcopy(moby + 0x10, g_projectile_target_pos);
            SubmitFlightStateHitRecord(moby, pvars, moby + 0x10);
            if (*(int *)(pvars + 0x24))
                part_spawn_shockwave_burst(moby + 0x10, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
            space_explosion_allocate_slot(moby + 0x10, 0, 0);
            moby_mark_spawned(moby);
        }
    }
}
