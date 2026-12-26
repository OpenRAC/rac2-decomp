#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilSmallEnemyVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 accel_70;
    /* 0x74 */ f32 accel_74;
    /* 0x78 */ f32 speed;
    /* 0x7C */ u8 pad_7C[0x54];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0x48];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x60];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x8C];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x10];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x40];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ f32 unk_288;
} YeedilSmallEnemyVars;

typedef int Q __attribute__((mode(TI)));
typedef union {
    Q q;
    float f[4];
} Vector;
extern int g_hero_vehicle_mode, g_frame_l20_counter;
extern int g_level_l20_progress_stage[];
extern float g_yeedil_small_speed_a __attribute__((sda));
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern float g_yeedil_small_near_distance __attribute__((sda));
extern float g_yeedil_small_leave_distance __attribute__((sda));
extern float g_yeedil_small_blend_frames __attribute__((sda));
extern float g_yeedil_small_speed_c __attribute__((sda));
extern float g_yeedil_small_accel_b __attribute__((sda));
extern float g_yeedil_small_far_distance;
extern Vector g_yeedil_small_local_vec SDATA(D_L20_001B2010);
extern void yeedil_small_enemy_init_damage_us2(char *), DeleteMoby(char *);
extern int flag_set_second_pending(char *), math_random_int_below(int), moby_dispatch_action_by_kind(char *, void *);
extern void SetDeathBits_us2(char *, int, int), part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_enter_state_six(char *), moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern void anim_start_blended(char *, int, int, int);
extern float vec_distance_xy(void *, void *);
extern int moby_turn_toward_target_and_step(char *, void *, float);
extern int yeedil_small_enemy_can_attack(char *);
extern float moby_get_anim_value(char *);
extern int moby_l01_turn_toward_target(char *, void *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step_us2(char *, float);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(void *, void *, int, int, float, float, float, int, int);
extern void euler_rotation_basis(void *, void *);
extern s32 cam_moby_update(char *);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern f32 ApproachValue(void *, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void moby_advance_frame_counter(char *);

/* Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt (USA v2.00). */
void yeedil_small_enemy_update_us2(Moby *moby) {
    Vector v;
    Q matrix[3];
    float length;
    YeedilSmallEnemyVars *vars = moby->pvars;
    int hit;

    yeedil_small_enemy_init_damage_us2(moby);
    if (g_hero_vehicle_mode == 2) {
        if (g_level_l20_progress_stage[0] >= 5) DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (flag_set_second_pending(moby)) vars->unk_284 = math_random_int_below(2);
        break;
    case 2:
        hit = moby_dispatch_action_by_kind(moby, (char *)vars + 0x140);
        if (hit & 1) {
            vars->unk_280 = 0;
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
        } else if (hit & 2) moby_set_state(moby, 3, 1);
        break;
    }
    switch (moby->state) {
    case 2: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 20);
            vars->speed = g_yeedil_small_speed_a * 0.0166666675f;
            vars->unk_288 = 1.0471977f;
        }
        distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (distance < g_yeedil_small_near_distance) vars->unk_288 = 2.0943954f;
        else if (g_yeedil_small_far_distance < distance) vars->unk_288 = 1.0471977f;
        if (vars->unk_D0 == 60) {
            vars->unk_D0 = 0;
            vars->unk_284 = (vars->unk_284 + 1) & 1;
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, vars->unk_284 ? vars->unk_288 : - vars->unk_288);
        if ((g_frame_l20_counter & 15) == (((int)moby >> 8) & 15) && yeedil_small_enemy_can_attack(moby)) {
            vars->unk_280 = 1;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 10);
            vars->speed = g_yeedil_small_speed_b * 0.0166666675f;
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, 0.0f);
        if (vars->unk_11C < g_yeedil_small_leave_distance) moby_set_state(moby, 4, -1);
        break;
    case 4: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 4) anim_start_blended(moby, 4, (int)g_yeedil_small_blend_frames, 10);
        }
        distance = moby_get_anim_value(moby);
        if (moby->seq == moby->next_seq && distance >= 9.0f && distance <= 17.0f) {
            float accel = g_yeedil_small_accel_b * 0.00027777778f;
            float speed = g_yeedil_small_speed_c * 0.0166666675f;
            vars->accel_74 = accel;
            vars->speed = speed;
            vars->accel_70 = accel;
            moby_l01_turn_toward_target(moby, &g_hero.motion);
        } else {
            moby_start_effect_from_entry(moby, fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        }
        {
            float accel = g_yeedil_small_accel_a * 0.00027777778f;
            float speed = g_yeedil_small_speed_b * 0.0166666675f;
            vars->accel_74 = accel;
            vars->speed = speed;
            vars->accel_70 = accel;
        }
        if (moby->seq == moby->next_seq && math_is_value_within_step_us2(moby, 14.0f)) {
            matrix_mul_vec3(&v, &g_yeedil_small_local_vec, moby->rot_rows);
            FastVecAdd(&v, &v, moby->position);
            coll_sweep_from_object(moby, &v, 0x04000001, 0, 0.333f, 2.0f, 1.0f, 1, 0);
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && vec_distance_xy(moby->position, g_hero.motion.pos) > g_yeedil_small_leave_distance) moby_set_state(moby, 3, -1);
        break;
    }
    case 7:
        moby->pvars = vars->unk_210;
        cam_moby_update(moby);
        moby->pvars = vars;
        coll_sweep_from_object(moby, moby->position, 0x04000000, 0, 0.5f, 5.0f, 1.0f, 1, 0);
        qzero_nc(&v);
        v.f[2] = vars->unk_288 * 0.0166666675f;
        euler_rotation_basis(matrix, &v);
        matrix_mul_vec3(vars->unk_210, vars->unk_210, matrix);
        length = vec_length_xy(vars->unk_210);
        if (length < 0.0500000045f) {
            ApproachValue(&length, 0.0f, 0.0027777778f);
            if (length <= 0.0f) moby_set_state(moby, 1, 1);
            else vec_set_length_xy(vars->unk_210, vars->unk_210, length);
        }
        if (moby->position[2] < vars->unk_180) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(moby)) {
            char *data = moby->pclass;
            int flags = *(int *)(data + 0x10);
            moby->ray_collision = 2;
            moby->collision = flags;
            moby->flags = *(u16 *)(data + 0x44) | 0x1000;
            matrix_mul_vec3(&v, vars->unk_230, moby->rot_rows);
            FastVecAdd(moby->position, &v, moby->position);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            qzero(moby->rot);
            moby->rot[2] = fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]);
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 5);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, 2, 1);
        break;
    case 5:
    case 6:
        break;
    }
    moby_advance_frame_counter(moby);
}
