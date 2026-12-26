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
    /* 0x208 */ u8 pad_208[0x68];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 pad_274[0xC];
    /* 0x280 */ s32 unk_280;
} YeedilSmallEnemyInitDamageVars;

/* func_US2_L20_00441208, the USA v2.00 copy of func_L20_0043FC70: the same C, where the arm
   for reaching zero clears st + 0x280 and calls func_US2_002A7AA8 and func_L01_003E9CF8
   instead of moving the object, and also sets obj + 0xA8 only there. */
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern float g_level_shared_float;
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, char *);
extern float ApproachValue(float *, float, float);
extern void SetDeathBits_us2(char *, int, int), part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_enter_state_six(char *);
extern int moby_apply_damage_to_object(char *, char *, int);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small Yeedil enemy on its first frame, then handles its hits, damage and death each frame (USA v2.00). */
void yeedil_small_enemy_init_damage_us2(Moby *moby) {
    YeedilSmallEnemyInitDamageVars *vars = moby->pvars;

    if (moby->state == 0) {
        vars->unk_170 = 0.5f;
        vars->unk_150 = 5;
        vars->unk_188 = 2;
        vars->unk_174 = 0.6f;
        vars->unk_17C = 0.15f;
        vars->unk_84 = 0.05f;
        vars->unk_54 = 0.3f;
        vars->unk_50 = 0.5f;
        vars->unk_58 = 0.4f;
        vars->unk_5C = 2.0f;
        vars->unk_60 = 1.57079649f;
        vars->unk_80 = 0.785398245f;
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
            float speed = g_yeedil_small_speed_b * 0.0166666675f;
            float accel = g_yeedil_small_accel_a * 0.00027777778f;

            vars->unk_132 = 0x78;
            vars->unk_134 = 0xB4;
            vars->angle = angle;
            vars->speed = speed;
            vars->accel_70 = accel;
            vars->accel_74 = accel;
        }
        vars->unk_88 |= 0x200;
        vars->unk_48 = FloatToInt(8.0f);
        vars->unk_4A = FloatToInt(12.0f);
        vars->unk_29 = 1;
        if (vars->unk_24 == 0) {
            vars->unk_24 = 3;
            vars->unk_20 = 3.0f;
        }
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (moby->next_seq != 0) {
            anim_start_blended(moby, 0, 0, 0);
        }
    }

    vars->unk_180 = g_level_shared_float;
    if (moby->state == 6) {
        return;
    }
    if (vars->unk_2E == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    vars->unk_2E = 1;

    if (moby->state == 7 && vars->unk_20 > 0.0f) {
        char *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength(moby, hit);

        ApproachValue(&vars->unk_20, 0.0f, damage);
        if (vars->unk_20 <= 0.0f) {
            vars->unk_280 = 0;
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
            moby->hit_slot = MOBY_NO_HIT;
        }
    } else {
        moby_apply_damage_to_object(moby, (char *)vars + 0x140, 0);
    }
    weapon_select_aim_target(moby, vars->unk_270, 0, 0, 64.0f, 0.0f);

    if (vars->unk_204 == 0) {
        Hero *hero = &g_hero;

        vars->unk_200 = hero->moby;
        qcopy(vars->unk_1F0, hero->moby->position);
        vars->unk_204 = 1;
    }
}
