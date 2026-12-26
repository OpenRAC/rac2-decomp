#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilSmallEnemyInitDamageVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3];
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x19];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ f32 accel_70;
    /* 0x74 */ f32 accel_74;
    /* 0x78 */ f32 speed;
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xA0];
    /* 0x12C */ f32 angle;
    /* 0x130 */ u8 pad_130[0x2];
    /* 0x132 */ s16 unk_132;
    /* 0x134 */ s16 unk_134;
    /* 0x136 */ u8 pad_136[0x1A];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 pad_151[0x1F];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x64];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x28];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x30];
    /* 0x270 */ s32 unk_270;
} YeedilSmallEnemyInitDamageVars;

typedef int Q __attribute__((mode(TI)));
typedef union {
    Q q;
    float f[4];
} Vector;
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern Vector g_yeedil_small_local_vec SDATA(D_L20_001B2010);
extern void yeedil_small_enemy_init_damage(char *), DeleteMoby(char *);
extern void moby_enter_state_six(char *), moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern s32 cam_moby_update(char *);
extern void vec_set_length_xy(void *, void *, float);
extern f32 ApproachValue(void *, float, float);
extern float g_level_shared_float;
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength_pal(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small enemy when it first appears. Each frame it also handles being hit, dying, and remembering the hero position. */
void yeedil_small_enemy_init_damage_pal(Moby *moby) {
    YeedilSmallEnemyInitDamageVars *st = moby->pvars;
    Vector offset_before;
    Vector offset_after;

    if (moby->state == 0) {
        st->unk_170 = 0.5f;
        st->unk_150 = 5;
        st->unk_188 = 2;
        st->unk_174 = 0.6f;
        st->unk_17C = 0.15f;
        st->unk_84 = 0.05f;
        st->unk_54 = 0.3f;
        st->unk_50 = 0.5f;
        st->unk_58 = 0.4f;
        st->unk_5C = 2.0f;
        st->unk_60 = 1.57079649f;
        st->unk_80 = 0.785398245f;
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
            float speed = g_yeedil_small_speed_b * 0.020000001f;
            float accel = g_yeedil_small_accel_a * 0.00040000002f;

            st->unk_132 = 0x64;
            st->unk_134 = 0x96;
            st->angle = angle;
            st->speed = speed;
            st->accel_70 = accel;
            st->accel_74 = accel;
        }
        st->unk_88 |= 0x200;
        st->unk_48 = FloatToInt(8.0f);
        st->unk_4A = FloatToInt(12.0f);
        st->unk_29 = 1;
        if (st->unk_24 == 0) {
            st->unk_24 = 3;
            st->unk_20 = 3.0f;
        }
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (moby->next_seq != 0) {
            anim_start_blended_pal(moby, 0, 0, 0);
        }
    }

    st->unk_180 = g_level_shared_float;
    if (moby->state == 6) {
        return;
    }
    if (st->unk_2E == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    st->unk_2E = 1;

    if (moby->state == 7 && st->unk_20 > 0.0f) {
        char *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength_pal(moby, hit);

        ApproachValue(&st->unk_20, 0.0f, damage);
        moby->hit_slot = MOBY_NO_HIT;
        if (st->unk_20 <= 0.0f) {
            moby->rot[1] = 0.0f;
            moby->rot[0] = 0.0f;
            matrix_mul_vec3(&offset_before, st->unk_230, moby->rot_rows);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            matrix_mul_vec3(&offset_after, st->unk_230, moby->rot_rows);
            FastVecSub(&offset_after, &offset_after, &offset_before);
            FastVecSub(moby->position, moby->position, &offset_after);
        }
    } else {
        moby_apply_damage_to_object_pal(moby, (char *)st + 0x140, 0);
    }
    weapon_select_aim_target(moby, st->unk_270, 0, 0, 64.0f, 0.0f);

    if (st->unk_204 == 0) {
        Hero *hero = &g_hero;

        st->unk_200 = hero->moby;
        qcopy(st->unk_1F0, hero->moby->position);
        st->unk_204 = 1;
    }
}
