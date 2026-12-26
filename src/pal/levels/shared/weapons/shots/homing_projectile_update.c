#include "common.h"
#include "pvars/homing_projectile4467.h"
#include "pvars/space_debris.h"
#include "pvars/space_enemy_and.h"
#include "structs/moby.h"
#include "structs/camera_view.h"
#include "structs/hit_info.h"


extern float math_random_angle(void);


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
extern int fast_dec_word_timer(void *);
extern unsigned char *space_explosion_allocate_slot(void *, int, int);
extern void DeleteMoby(void *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void record_claim_effect_slot_pal(void *, void *, int);
extern void record_animate_owned(char *);
extern void record_update_owned_effects(char *);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern int coll_process_hit(void *, float, int, char *, void *);
extern int GetCollHitMaterial(void);
extern int coll_test_point(void *, float, int, void *);
extern void SubmitFlightStateHitRecord(char *, char *, char *);
extern char *moby_spawn_large_explosion_pal(char *, int, int, int, int, int, int, int, int, int, int, float);

/* Moves the projectile along its velocity, slowing it and spinning its two angles. When its life
   runs out or it leaves the 2..1021 box it releases all twenty-four records, bursts and removes
   itself. Each time its second timer expires it throws a hit record towards a random point 21
   units away. On hitting the world it submits its hit record, bursts and removes itself. */
void homing_l05_projectile_update_pal(Moby *moby)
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
        record_claim_effect_slot_pal(moby, target_point, 1);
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
                moby_spawn_large_explosion_pal(moby->position, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
            space_explosion_allocate_slot(moby->position, 0, 0);
            DeleteMoby(moby);
        }
    }
}
