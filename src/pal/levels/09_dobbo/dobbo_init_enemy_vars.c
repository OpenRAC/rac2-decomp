#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShotsAtVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x10B];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ void *unk_150;
    /* 0x154 */ u8 pad_154[0x23C];
    /* 0x390 */ f32 unk_390[4];
    /* 0x3A0 */ u8 pad_3A0[0x72];
    /* 0x412 */ s16 unk_412;
    /* 0x414 */ u8 pad_414[0x12];
    /* 0x426 */ s16 unk_426;
    /* 0x428 */ u8 unk_428;
    /* 0x429 */ u8 unk_429;
    /* 0x42A */ u8 timer;
    /* 0x42B */ u8 unk_42B;
    /* 0x42C */ u8 pad_42C[0x15];
    /* 0x441 */ u8 unk_441;
} ShotsAtVars;

extern float coll_probe_ground_height_below(void *, int, float);
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern float g_dobbo_height_base_offset __attribute__((sda));
extern char *g_path_l09_table[];
typedef struct {
    char pad_0[0x28];
    signed char field_28;
    char pad_29[0x7];
    int field_30;
    char pad_34[0x14];
    signed char field_48;
    char pad_49[0x1];
    signed char field_4A;
    char pad_4B[0x15];
    signed char field_60;
    signed char field_61;
    signed char field_62;
    char pad_63[0x3];
    signed char field_66;
    signed char field_67;
    char pad_68[0x4];
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    char pad_88[0x4];
    float field_8C;
    char pad_90[0x8];
    int field_98;
    char pad_9C[0x20];
    signed char field_BC;
    signed char field_BD;
    signed char field_BE;
    signed char field_BF;
    char pad_C0[0x2];
    signed char field_C2;
    signed char field_C3;
    char pad_C4[0x2];
    signed char field_C6;
    char pad_C7[0x39];
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    char pad_114[0x18];
    float field_12C;
    float field_130;
    char pad_134[0x4];
    int field_138;
    int field_13C;
    char pad_140[0x9C];
    float field_1DC;
    char pad_1E0[0x2];
    short field_1E2;
    short field_1E4;
    char pad_1E6[0x1A];
    float field_200;
    char pad_204[0x8];
    float field_20C;
    float field_210;
    char pad_214[0x2C];
    int field_240;
    char pad_244[0xC];
    int field_250;
    int field_254;
    int field_258;
    char pad_25C[0x4];
    float field_260;
    float field_264;
    char pad_268[0xC];
    short field_274;
    char pad_276[0x12];
    float field_288;
    int field_28C;
    char pad_290[0x4];
    float field_294;
} DobboInitData;

/* Runs on the object's first update: fills in its record's defaults, resolves the angles from
   degrees and, when the record names a path node, moves the object to it. */
void dobbo_init_enemy_vars_pal(Moby *obj) {
    DobboInitData *data = obj->pvars;
    float value;
    int one;
    data->field_288 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
    value = data->field_288 + g_dobbo_height_base_offset;
    data->field_294 = value;
    if (value < data->field_264) data->field_294 = data->field_264;
    data->field_274 = -1;
    if (data->field_260 == -1.0f) data->field_260 = 0.0174532942f * math_random_signed_float_range(25.0f, 100.0f);
    else data->field_260 *= 0.0174532942f;
    data->field_48 = FloatToInt(15.0f);
    data->field_4A = FloatToInt(2.4f);
    data->field_60 = 9;
    data->field_61 = 0;
    data->field_62 = 0;
    data->field_66 = 0;
    data->field_67 = 0;
    one = 1;
    data->field_6C = 0.120000005f;
    data->field_70 = 0.080000006f;
    data->field_98 = one;
    data->field_78 = 0.012f;
    data->field_7C = data->field_74 = 0.006f;
    data->field_80 = 0.5f;
    data->field_84 = g_dobbo_height_base_offset;
    data->field_8C = 0.4f;
    data->field_C3 = data->field_C2 = data->field_BF = data->field_BE = data->field_BD = data->field_BC = -1;
    data->field_C6 = one;
    data->field_100 = 1.0f;
    data->field_104 = 1.1f;
    data->field_10C = data->field_108 = 2.8f;
    data->field_110 = 3.14159274f;
    data->field_130 = 25.1327438f;
    data->field_12C = 0.00112f;
    if (data->field_258 != -1) data->field_13C = data->field_258;
    else data->field_13C = data->field_254;
    data->field_1E4 = 200;
    data->field_138 |= 0x10;
    data->field_1DC = data->field_260 * 0.017453294f;
    data->field_1E2 = 100;
    moby_set_controller_speed_limits(obj, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
    qcopy((char *)data+0x1F0, obj->position);
    data->field_200 = 1.0f;
    data->field_20C = 5.0f;
    data->field_210 = 10.0f;
    data->field_28 = 3;
    data->field_28C = data->field_240;
    data->field_30 = 0;
    if (data->field_250 != -1) {
        qcopy(obj->position, g_path_l09_table[data->field_250] + 0x10);
        moby_set_state(obj, 1, 0);
    } else moby_set_state(obj, 2, 2);
    if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 1);
}

/*
 * func_PAL_L09_00403698, the PAL copy of func_L09_003FEAE8: the same C, where 600 becomes 500,
 * 0.016666668f becomes 0.020000001f, and D_L09_001B11C8 and D_L09_001B11CC are read as words and
 * scaled to 50 Hz.
 */
extern void vec_scale_to_length(float, void *, void *);
extern float g_dobbo_shot_speed __attribute__((sda));
extern float g_dobbo_projectile_size __attribute__((sda));
extern s32 g_dobbo_shot_interval __attribute__((sda));
extern s32 g_dobbo_shot_sound __attribute__((sda));
extern s32 g_dobbo_shot_cooldown __attribute__((sda));
extern s32 g_dobbo_burst_count __attribute__((sda));
extern s32 g_dobbo_shot_delay __attribute__((sda));
extern float vec_distance_xy(char *moby, char *a1);
extern void moby_transform_joint_point(char *moby, s32 a1, void *a2);
extern void FastVecSub(float *moby, char *a1, float *a2);
extern char *projectile_l09_spawn(float *moby, char *a1, float *a2, s32 a3, s32 t0, float f12, float f13, float f14, float f15);
extern s32 PlayMobySound(s32 moby, s32 a1, char *a2);
extern s32 fast_dec_byte_timer(char *moby);

/* Shoots at the hero when he is close: picks a muzzle, fires a shot, plays a sound and then waits to reload (PAL: 50 Hz timings). */
void dobbo_fire_shots_at_hero_pal(Moby *moby) {
    ShotsAtVars *vars = moby->pvars;
    float matrix[16];
    float aim_vec[4];

    {
        if (vars->unk_42B != 0 && vec_distance_xy(vars->unk_390, ((char *)vars->unk_150) + 0x10) < 3.0f) {
            vars->unk_412 = 500;
            if (vars->unk_426 == 0 && vars->unk_428 == 0) {
                moby_transform_joint_point(moby, vars->unk_429 + 4, matrix);
                if (vars->unk_441 && vec_distance_xy(vars->unk_140, vars->unk_390) < 3.0f) {
                    FastVecSub(aim_vec, vars->unk_140, matrix + 12);
                } else {
                    FastVecSub(aim_vec, vars->unk_390, matrix + 12);
                }
                vec_scale_to_length(g_dobbo_shot_speed * 0.020000001f, aim_vec, aim_vec);
                projectile_l09_spawn(matrix + 12, moby, aim_vec, 1, 1, (float)vars->unk_34, g_dobbo_projectile_size, 1.0f, 0.5f);
                if (vars->timer % g_dobbo_shot_interval == 0)
                    PlayMobySound(g_dobbo_shot_sound, 0, moby);
                vars->unk_429 ^= 1;
                vars->timer += 1;
                vars->unk_428 = (g_dobbo_shot_cooldown * 5 + 2) / 6;
                if (g_dobbo_burst_count < vars->timer) {
                    vars->timer = 0;
                    vars->unk_426 = (g_dobbo_shot_delay * 5 + 2) / 6;
                }
            }
        } else if (vars->unk_428 == 0) {
            if (fast_dec_byte_timer(&vars->timer) == 0)
                vars->unk_428 = (g_dobbo_shot_cooldown * 5 + 2) / 6;
        }
    }
}
