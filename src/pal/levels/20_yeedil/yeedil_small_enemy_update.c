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
extern void yeedil_small_enemy_init_damage_pal(char *), DeleteMoby(char *);
extern int flag_set_second_pending(char *), math_random_int_below(int), moby_dispatch_action_by_kind(char *, void *);
extern void SetDeathBits_pal(char *, int, int), part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_enter_state_six(char *), moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern float vec_distance_xy(void *, void *);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int yeedil_small_enemy_can_attack(char *);
extern float moby_get_anim_value(char *);
extern int moby_l01_turn_toward_target_pal(char *, void *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step_pal(char *, float);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(void *, void *, int, int, float, float, float, int, int);
extern void euler_rotation_basis(void *, void *);
extern s32 cam_moby_update_pal(char *);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern f32 ApproachValue(void *, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void moby_advance_frame_counter(char *);

/* Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt. (PAL: 50 Hz timings) */
void yeedil_small_enemy_update_pal(Moby *obj) {
    Vector v;
    Q matrix[3];
    float length;
    YeedilSmallEnemyVars *st = obj->pvars;
    int hit;

    yeedil_small_enemy_init_damage_pal(obj);
    if (g_hero_vehicle_mode == 2) {
        if (g_level_l20_progress_stage[0] >= 5) DeleteMoby(obj);
        return;
    }
    switch (obj->behavior) {
    case 0:
        break;
    case 1:
        if (flag_set_second_pending(obj)) st->unk_284 = math_random_int_below(2);
        break;
    case 2:
        hit = moby_dispatch_action_by_kind(obj, (char *)st + 0x140);
        if (hit & 1) {
            st->unk_280 = 0;
            SetDeathBits_pal(obj, 0, 3);
            part_queue_moby_for_glow(obj, 0, moby_enter_state_six);
        } else if (hit & 2) moby_set_state(obj, 3, 1);
        break;
    }
    switch (obj->state) {
    case 2: {
        float distance;
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 2) anim_start_blended_pal(obj, 2, 0, 17);
            st->speed = g_yeedil_small_speed_a * 0.020000001f;
            st->unk_288 = 1.0471977f;
        }
        distance = vec_distance_xy(obj->position, g_hero.motion.pos);
        if (distance < g_yeedil_small_near_distance) st->unk_288 = 2.0943954f;
        else if (g_yeedil_small_far_distance < distance) st->unk_288 = 1.0471977f;
        if (st->unk_D0 == 50) {
            st->unk_D0 = 0;
            st->unk_284 = (st->unk_284 + 1) & 1;
        }
        moby_turn_toward_target_and_step_pal(obj, g_hero.motion.pos, st->unk_284 ? st->unk_288 : - st->unk_288);
        if ((g_frame_l20_counter & 15) == (((int)obj >> 8) & 15) && yeedil_small_enemy_can_attack(obj)) {
            st->unk_280 = 1;
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 2) anim_start_blended_pal(obj, 2, 0, 8);
            st->speed = g_yeedil_small_speed_b * 0.020000001f;
        }
        moby_turn_toward_target_and_step_pal(obj, g_hero.motion.pos, 0.0f);
        if (st->unk_11C < g_yeedil_small_leave_distance) moby_set_state(obj, 4, -1);
        break;
    case 4: {
        float distance;
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 4) anim_start_blended_pal(obj, 4, (int)g_yeedil_small_blend_frames, 8);
        }
        distance = moby_get_anim_value(obj);
        if (obj->seq == obj->next_seq && distance >= 9.0f && distance <= 17.0f) {
            float accel = g_yeedil_small_accel_b * 0.00040000002f;
            float speed = g_yeedil_small_speed_c * 0.020000001f;
            st->accel_74 = accel;
            st->speed = speed;
            st->accel_70 = accel;
            moby_l01_turn_toward_target_pal(obj, &g_hero.motion);
        } else {
            moby_start_effect_from_entry(obj, fast_arc_tan(
                g_hero.motion.pos[0] - obj->position[0],
                g_hero.motion.pos[1] - obj->position[1]));
        }
        {
            float accel = g_yeedil_small_accel_a * 0.00040000002f;
            float speed = g_yeedil_small_speed_b * 0.020000001f;
            st->accel_74 = accel;
            st->speed = speed;
            st->accel_70 = accel;
        }
        if (obj->seq == obj->next_seq && math_is_value_within_step_pal(obj, 14.0f)) {
            matrix_mul_vec3(&v, &g_yeedil_small_local_vec, obj->rot_rows);
            FastVecAdd(&v, &v, obj->position);
            coll_sweep_from_object(obj, &v, 0x04000001, 0, 0.333f, 2.0f, 1.0f, 1, 0);
        }
        if ((obj->anim_flags & MOBY_ANIM_ENDED) && vec_distance_xy(obj->position, g_hero.motion.pos) > g_yeedil_small_leave_distance) moby_set_state(obj, 3, -1);
        break;
    }
    case 7:
        obj->pvars = st->unk_210;
        cam_moby_update_pal(obj);
        obj->pvars = st;
        coll_sweep_from_object(obj, obj->position, 0x04000000, 0, 0.5f, 5.0f, 1.0f, 1, 0);
        qzero_nc(&v);
        v.f[2] = st->unk_288 * 0.019867549f;
        euler_rotation_basis(matrix, &v);
        matrix_mul_vec3(st->unk_210, st->unk_210, matrix);
        length = vec_length_xy(st->unk_210);
        if (length < 0.060000002f) {
            ApproachValue(&length, 0.0f, 0.004f);
            if (length <= 0.0f) moby_set_state(obj, 1, 1);
            else vec_set_length_xy(st->unk_210, st->unk_210, length);
        }
        if (obj->position[2] < st->unk_180) {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(obj, 6, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(obj)) {
            char *data = obj->pclass;
            int flags = *(int *)(data + 0x10);
            obj->ray_collision = 2;
            obj->collision = flags;
            obj->flags = *(u16 *)(data + 0x44) | 0x1000;
            matrix_mul_vec3(&v, st->unk_230, obj->rot_rows);
            FastVecAdd(obj->position, &v, obj->position);
            obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            qzero(obj->rot);
            obj->rot[2] = fast_arc_tan(
                g_hero.motion.pos[0] - obj->position[0],
                g_hero.motion.pos[1] - obj->position[1]);
            if (obj->next_seq != 3) anim_start_blended_pal(obj, 3, 0, 4);
        }
        if (obj->anim_flags & MOBY_ANIM_ENDED) moby_set_state(obj, 2, 1);
        break;
    case 5:
    case 6:
        break;
    }
    moby_advance_frame_counter(obj);
}
