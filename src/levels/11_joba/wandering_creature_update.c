#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaWanderingCreatureVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x18];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x48];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x6C];
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 target[4];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 radius;
    /* 0x13C */ u8 pad_13C[0x4];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ u8 pad_148[0x8];
    /* 0x150 */ s32 unk_150;
} JobaWanderingCreatureVars;

extern int g_enemy_freeze_flag[];
extern unsigned int g_pad_held_flags __attribute__((nosda));
extern int *g_path_l11_table[];
extern float g_wander_angle_param __attribute__((sda));
extern float g_wander_angle_speed __attribute__((sda));
extern int g_creature_burst_count;
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void math_random_planar_offset(float *, float);
extern void FastVecAdd(float *, float *, float *);
extern void moby_set_state(u8 *, int, int);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int math_random_int_range(int, int);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern int hero_set_control_motion_and_step(char *, void *);
extern float MobySpringTurn(void *, float *, float, float, float, float);
extern void DeleteMoby(void *);
extern float fast_arc_tan(float, float);
extern void math_update_wrapped_angle_offset(float *, float *, float *, float, float, float);
extern int moby_l01_turn_toward_target(char *, char *);
extern void vec_random_direction(float *, float, float);
extern u8 *debris_l11_spawn_piece(u8 *, float *, float *);
extern void *moby_get_hit(void *, unsigned int, int);
extern void value_set_and_smooth(void *, float *, float, int, int);

/* Level-11 creature update, a state machine on object[0x20]: wanders between random points
 * near its spawn, follows a path from D_L11_001FF580, or turns away from the hero; when hit it
 * bursts into 14 pieces (func_L11_00396DC8), counts towards D_L11_001AED08 and deletes itself. */
void wandering_l11_creature_update(Moby *object) {
    float motion[4], previous[4];
    JobaWanderingCreatureVars *vars;
    int *path;
    float *point;
    float angle, distance;
    int first, second;
    u16 timer;
    if (g_enemy_freeze_flag[0]) return;
    vars = object->pvars;
    switch (object->state) {
    case 0:
        vars->unk_18 = &vars->unk_20;
        object->scale *= 1.5f;
        qcopy(vars->unk_110, object->position);
        vars->unk_24 = vars->unk_20 = 0.4f;
        vars->unk_54 = 0.25f;
        vars->unk_2C = vars->unk_28 = 0.6f;
        vars->unk_50 = vars->unk_30 = 1.48353004f;
        vars->unk_4C = 0.00138888892f;
        moby_set_controller_speed_limits(object, 0.000555555569f, 0.0166666675f, 0.00116355298f, 0.104719773f);
        math_random_planar_offset(vars->target, 4.0f);
        FastVecAdd(vars->target, vars->target, vars->unk_110);
        moby_set_state(object, vars->unk_130, -1);
        object->update_dist = 255;
        first = math_random_int_below(8);
        second = math_random_int_below(18);
        anim_start_blended(object, 0, first, second);
        vars->unk_144 = 0;
        if (vars->unk_140 != -1 && vars->unk_130 != 8) {
            object->scale *= 1.5f;
            if (object->next_seq != 4) {
                first = math_random_int_below(3);
                second = math_random_int_below(8);
                anim_start_blended(object, 4, first, second + 10);
            }
            moby_set_state(object, 7, -1);
        }
        break;
    case 2:
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 9.0f) {
            if (object->next_seq != 3) anim_start_blended(object, 3, 0, 10);
            moby_set_state(object, 4, -1);
            break;
        }
        if (g_hero.items[0].item_id != ITEM_WRENCH && g_hero.items[0].item_id != ITEM_SWINGSHOT && (g_pad_held_flags & 0x20)) {
            if (!(vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f) || vars->unk_150) break;
            vars->unk_134 = (float)math_random_int_range(170, 190);
            if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
            vars->radius = 0.083333336f;
            moby_set_state(object, 6, -1);
        }
        break;
    case 4:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_134 = (float)math_random_int_range(170, 190);
            if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
            vars->radius = 0.033333335f;
            moby_set_state(object, 5, -1);
        }
        break;
    case 5:
        vars->radius += 0.008333334f;
        if (vars->radius > 0.116666675f) vars->radius = 0.116666675f;
        qcopy(previous, object->position);
        angle = FastAddRotations(object->rot[2], vars->unk_134 * 0.017453294f);
        vec_build_spherical_offset(motion, vars->radius, angle, 2.96706009f);
        hero_set_control_motion_and_step((char *)object, motion);
        if (vec_distance_xy(object->position, previous) < vars->radius) {
            angle = FastAddRotations(object->rot[2], 3.141593f);
            MobySpringTurn(object, (float *)((u8 *)vars + 0x13C), angle, 0.000199999995f, 0.00200000009f, 0.04f);
        }
        if (vec_distance_xy(object->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(object);
            return;
        }
        math_update_wrapped_angle_offset((float *)object, (float *)((u8 *)vars + 0x148), (float *)((u8 *)vars + 0x14C), g_wander_angle_param, g_wander_angle_speed * 0.00029088825f, -1.0f);
        break;
    case 6:
        vars->radius += 0.008333334f;
        if (vars->radius > 0.416666687f) vars->radius = 0.416666687f;
        angle = FastAddRotations(object->rot[2], vars->unk_134 * 0.017453294f);
        vec_build_spherical_offset(motion, vars->radius, angle, 2.96706009f);
        FastVecAdd(object->position, object->position, motion);
        if (vec_distance_xy(object->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(object);
            return;
        }
        break;
    case 7:
        path = g_path_l11_table[vars->unk_140];
        distance = vec_distance_xy(object->position, path + 4 + vars->unk_144 * 4);
        point = (float *)((u8 *)path + vars->unk_144 * 16);
        angle = fast_arc_tan(distance, point[6] - object->position[2]);
        vec_build_spherical_offset(motion, 0.116666675f, object->rot[2], angle);
        point = (float *)((u8 *)path + vars->unk_144 * 16);
        angle = fast_arc_tan(point[4] - object->position[0], point[5] - object->position[1]);
        MobySpringTurn(object, (float *)((u8 *)vars + 0x13C), angle, 9.99999975e-05f, 0.00100000005f, 0.02f);
        FastVecAdd(object->position, object->position, motion);
        if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
        if (vec_distance_xy(object->position, path + 4 + vars->unk_144 * 4) < 0.5f) {
            ++vars->unk_144;
            if (vars->unk_144 >= *path - 1) vars->unk_144 = *path - 1;
        }
        math_update_wrapped_angle_offset((float *)object, (float *)((u8 *)vars + 0x148), (float *)((u8 *)vars + 0x14C), g_wander_angle_param, g_wander_angle_speed * 0.00029088825f, -1.0f);
        break;
    case 8:
        if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
        if (vec_distance_xy(object->position, vars->target) < 0.5f ||
            vars->unk_A0 || object->state_time >= 240) {
            object->state_time = 0;
            vars->unk_A0 = 0;
            math_random_planar_offset(vars->target, 4.0f);
            FastVecAdd(vars->target, vars->target, vars->unk_110);
            if (math_random_int_below(4) == 1) {
                if (object->next_seq != 1) anim_start_blended(object, 1, 0, 10);
                moby_set_state(object, 9, -1);
            }
        } else {
            moby_l01_turn_toward_target((char *)object, vars->target);
        }
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 10.0f) {
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            moby_set_state(object, 4, -1);
        }
        break;
    case 9:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, 8, -1);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
        }
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 10.0f) {
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            moby_set_state(object, 4, -1);
        }
        break;
    }
    timer = object->state_time;
    if (timer < 65535) object->state_time = timer + 1;
    if (object->seq == 4) object->anim_speed = 2.5f;
    else if (object->seq) object->anim_speed = 1.0f;
    if (moby_get_hit(object, 0x10000, 0)) {
        int i;
        for (i = 0; i < 14; i++) {
            u8 *particle;
            vec_random_direction(motion, 0.06666667f, 0.100000009f);
            particle = debris_l11_spawn_piece(object, object->position, motion);
            particle[0x30] = *(u16 *)(particle + 0x32) = 255;
        }
        ++g_creature_burst_count;
        DeleteMoby(object);
    } else {
        value_set_and_smooth(object, (float *)((u8 *)vars + 0x160), 2.5f, 0, 1);
    }
}
