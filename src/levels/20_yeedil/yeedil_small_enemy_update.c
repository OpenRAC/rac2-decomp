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
extern void yeedil_small_enemy_init_damage(char *), DeleteMoby(char *);
extern int flag_set_second_pending(char *), math_random_int_below(int), moby_dispatch_action_by_kind(char *, void *);
extern void SetDeathBits(char *, int, int), part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_enter_state_six(char *), moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern void anim_start_blended(char *, int, int, int);
extern float vec_distance_xy(void *, void *);
extern int moby_turn_toward_target_and_step(char *, void *, float);
extern int yeedil_small_enemy_can_attack(Moby *);
extern float moby_get_anim_value(char *);
extern int moby_l01_turn_toward_target(char *, void *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step(char *, float);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(void *, void *, int, int, float, float, float, int, int);
extern void euler_rotation_basis(void *, void *);
extern s32 cam_moby_update(char *);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern f32 ApproachValue(void *, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void moby_advance_frame_counter(char *);

/* Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt. */
void yeedil_small_enemy_update(Moby *moby) {
    Vector point;
    Q matrix[3];
    float length;
    YeedilSmallEnemyVars *st = moby->pvars;
    int hit;

    yeedil_small_enemy_init_damage(moby);
    if (g_hero_vehicle_mode == 2) {
        if (g_level_l20_progress_stage[0] >= 5) DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        break;
    case 1:
        if (flag_set_second_pending(moby)) st->unk_284 = math_random_int_below(2);
        break;
    case 2:
        hit = moby_dispatch_action_by_kind(moby, (char *)st + 0x140);
        if (hit & 1) {
            st->unk_280 = 0;
            SetDeathBits(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
        } else if (hit & 2) moby_set_state(moby, 3, 1);
        break;
    }
    switch (moby->state) {
    case 2: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 20);
            st->speed = g_yeedil_small_speed_a * 0.0166666675f;
            st->unk_288 = 1.0471977f;
        }
        distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (distance < g_yeedil_small_near_distance) st->unk_288 = 2.0943954f;
        else if (g_yeedil_small_far_distance < distance) st->unk_288 = 1.0471977f;
        if (st->unk_D0 == 60) {
            st->unk_D0 = 0;
            st->unk_284 = (st->unk_284 + 1) & 1;
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, st->unk_284 ? st->unk_288 : - st->unk_288);
        if ((g_frame_l20_counter & 15) == (((int)moby >> 8) & 15) && yeedil_small_enemy_can_attack(moby)) {
            st->unk_280 = 1;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 10);
            st->speed = g_yeedil_small_speed_b * 0.0166666675f;
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, 0.0f);
        if (st->unk_11C < g_yeedil_small_leave_distance) moby_set_state(moby, 4, -1);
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
            st->accel_74 = accel;
            st->speed = speed;
            st->accel_70 = accel;
            moby_l01_turn_toward_target(moby, &g_hero.motion);
        } else {
            moby_start_effect_from_entry(moby, fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        }
        {
            float accel = g_yeedil_small_accel_a * 0.00027777778f;
            float speed = g_yeedil_small_speed_b * 0.0166666675f;
            st->accel_74 = accel;
            st->speed = speed;
            st->accel_70 = accel;
        }
        if (moby->seq == moby->next_seq && math_is_value_within_step(moby, 14.0f)) {
            matrix_mul_vec3(&point, &g_yeedil_small_local_vec, moby->rot_rows);
            FastVecAdd(&point, &point, moby->position);
            coll_sweep_from_object(moby, &point, 0x04000001, 0, 0.333f, 2.0f, 1.0f, 1, 0);
        }
        if ((moby->anim_flags & 2) && vec_distance_xy(moby->position, g_hero.motion.pos) > g_yeedil_small_leave_distance) moby_set_state(moby, 3, -1);
        break;
    }
    case 7:
        moby->pvars = st->unk_210;
        cam_moby_update(moby);
        moby->pvars = st;
        coll_sweep_from_object(moby, moby->position, 0x04000000, 0, 0.5f, 5.0f, 1.0f, 1, 0);
        qzero_nc(&point);
        point.f[2] = st->unk_288 * 0.0166666675f;
        euler_rotation_basis(matrix, &point);
        matrix_mul_vec3(st->unk_210, st->unk_210, matrix);
        length = vec_length_xy(st->unk_210);
        if (length < 0.0500000045f) {
            ApproachValue(&length, 0.0f, 0.0027777778f);
            if (length <= 0.0f) moby_set_state(moby, 1, 1);
            else vec_set_length_xy(st->unk_210, st->unk_210, length);
        }
        if (moby->position[2] < st->unk_180) {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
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
            matrix_mul_vec3(&point, st->unk_230, moby->rot_rows);
            FastVecAdd(moby->position, &point, moby->position);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            qzero(moby->rot);
            moby->rot[2] = fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]);
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 5);
        }
        if (moby->anim_flags & 2) moby_set_state(moby, 2, 1);
        break;
    case 5:
    case 6:
        break;
    }
    moby_advance_frame_counter(moby);
}

extern float g_level_shared_float;
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern int moby_apply_damage_to_object(char *, char *, int);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small enemy when it first appears. Each frame it also handles being hit, dying, and remembering the hero position. */
void yeedil_small_enemy_init_damage(char *moby) {
    char *st = *(char **)(moby + 0x68);
    Vector offset_before;
    Vector offset_after;

    if (*(unsigned char *)(moby + 0x20) == 0) {
        *(float *)(st + 0x170) = 0.5f;
        *(unsigned char *)(st + 0x150) = 5;
        *(int *)(st + 0x188) = 2;
        *(float *)(st + 0x174) = 0.6f;
        *(float *)(st + 0x17C) = 0.15f;
        *(float *)(st + 0x84) = 0.05f;
        *(float *)(st + 0x54) = 0.3f;
        *(float *)(st + 0x50) = 0.5f;
        *(float *)(st + 0x58) = 0.4f;
        *(float *)(st + 0x5C) = 2.0f;
        *(float *)(st + 0x60) = 1.57079649f;
        *(float *)(st + 0x80) = 0.785398245f;
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
            float speed = g_yeedil_small_speed_b * 0.0166666675f;
            float accel = g_yeedil_small_accel_a * 0.00027777778f;

            *(short *)(st + 0x132) = 0x78;
            *(short *)(st + 0x134) = 0xB4;
            *(float *)(st + 0x12C) = angle;
            *(float *)(st + 0x78) = speed;
            *(float *)(st + 0x70) = accel;
            *(float *)(st + 0x74) = accel;
        }
        *(int *)(st + 0x88) |= 0x200;
        *(unsigned char *)(st + 0x48) = FloatToInt(8.0f);
        *(unsigned char *)(st + 0x4A) = FloatToInt(12.0f);
        *(unsigned char *)(st + 0x29) = 1;
        if (*(short *)(st + 0x24) == 0) {
            *(short *)(st + 0x24) = 3;
            *(float *)(st + 0x20) = 3.0f;
        }
        *(int *)(moby + 0x98) = 0;
        *(unsigned short *)(moby + 0x34) = (*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (*(unsigned char *)(moby + 0x43) != 0) {
            anim_start_blended(moby, 0, 0, 0);
        }
    }

    *(float *)(st + 0x180) = g_level_shared_float;
    if (*(unsigned char *)(moby + 0x20) == 6) {
        return;
    }
    if (*(unsigned char *)(st + 0x2E) == 2) {
        *(int *)(moby + 0x98) = 0;
        *(unsigned short *)(moby + 0x34) = (*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    *(unsigned char *)(st + 0x2E) = 1;

    if (*(unsigned char *)(moby + 0x20) == 7 && *(float *)(st + 0x20) > 0.0f) {
        char *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength(moby, hit);

        ApproachValue(st + 0x20, 0.0f, damage);
        *(unsigned char *)(moby + 0xA8) = 0xFF;
        if (*(float *)(st + 0x20) <= 0.0f) {
            *(float *)(moby + 0xF4) = 0.0f;
            *(float *)(moby + 0xF0) = 0.0f;
            matrix_mul_vec3(&offset_before, st + 0x230, moby + 0xC0);
            euler_rotation_basis(moby + 0xC0, moby + 0xF0);
            matrix_mul_vec3(&offset_after, st + 0x230, moby + 0xC0);
            FastVecSub(&offset_after, &offset_after, &offset_before);
            FastVecSub(moby + 0x10, moby + 0x10, &offset_after);
        }
    } else {
        moby_apply_damage_to_object(moby, st + 0x140, 0);
    }
    weapon_select_aim_target(moby, *(int *)(st + 0x270), 0, 0, 64.0f, 0.0f);

    if (*(int *)(st + 0x204) == 0) {
        Hero *g = &g_hero;

        *(char **)(st + 0x200) = g->moby;
        qcopy(st + 0x1F0, g->moby->position);
        *(int *)(st + 0x204) = 1;
    }
}

extern int g_yeedil_small_group_limit __attribute__((sda));
extern int g_group_count __attribute__((sda));
extern unsigned short *g_group_l20_id_lists[];
extern char *g_group_l20_member_table;

/* Returns 0 when D_L20_001B2020 or more other objects of this object's group (the
   0x7FFF-masked id list at D_L20_001FBB20[obj[0x21]]) are busy (state +0x280) or are
   closer to D_00189EA0 than it; 1 otherwise.  The loop is the group-iteration form used
   by func_00325DA0. */
/* Decides whether this enemy may start attacking. It says no if too many others in its group are already attacking or are closer to the hero. */
int yeedil_small_enemy_can_attack(Moby *moby) {
    float hero_distance;
    int closer = 0;
    int busy = 0;
    unsigned short *id_list;
    Moby *other;

    hero_distance = vec_distance_xy(moby->position, g_hero.motion.pos);
    for (id_list = g_group_l20_id_lists[moby->group];
         moby->group != 0xFF && moby->group <= g_group_count && id_list != 0 &&
         ((id_list != 0 && (short)id_list[-1] >= 0) || id_list == g_group_l20_id_lists[moby->group]);
         id_list++) {
        other = g_group_l20_member_table + ((*id_list & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other != moby && other->state != 6) {
            if (*(int *)(other->pvars + 0x280) != 0)
                busy++;
            if (busy >= g_yeedil_small_group_limit)
                return 0;
            if (hero_distance > vec_distance_xy(other->position, g_hero.motion.pos))
                closer++;
            if (closer >= g_yeedil_small_group_limit)
                return 0;
        }
    }
    return 1;
}
