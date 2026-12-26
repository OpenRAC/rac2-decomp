#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboOrbitHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 timer;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ void *target;
    /* 0x30 */ f32 unk_30[4];
} DobboOrbitHomingShotVars;

typedef int TI16 __attribute__((mode(TI)));

extern int PlayMobySound(int, int, u8 *);

extern void DeleteMoby(u8 *object);

/* the steering constants of the homing shot */
extern float g_homing_shot_turn_a __attribute__((sda));

extern float g_homing_shot_turn_b __attribute__((sda));

extern float g_homing_shot_limit_a __attribute__((sda));

extern float g_homing_shot_limit_b __attribute__((sda));

extern float g_homing_l22_shot_quat_scale __attribute__((sda));

extern float g_homing_shot_offset_scale __attribute__((sda));

/* Absolute scalar view; the surrounding object extent is unqualified. */
extern float g_homing_shot_params[] __attribute__((sda));

extern u8 g_effect_position_params[] __attribute__((sda));

/* the last hit reported by the collision query */
typedef struct {
    u8 pad[0x18];
    u8 *f18;
    s32 f1C;
    TI16 f20;
} L22Hit;

extern L22Hit g_collision_l22_result;

/* the record the collision query and the damage call read */
typedef struct {
    float v[4] __attribute__((aligned(16)));
    u8 *source;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    float f1C;
    s32 f20;
} L22Rec;

extern void gravity_get_up_direction(void *, void *, s32);

extern float ApproachValue(float *, float, float);

extern void vec_scale_to_length(void *, void *, float);

extern void FastVecCross(void *, void *, void *);

extern void FastVecScale(void *, void *, float);

extern float FastVecLength(void *);

extern float square_root(float);

extern void quaternion_to_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern void FastVecAdd(void *, void *, void *);

extern void FastVecSub(void *, void *, void *);

extern float FastVecDot(void *, void *);

extern float math_random_float_range(float, float);

extern s32 math_random_int_below(s32);

extern void vec_random_direction(void *, float, float);

extern s32 CollLine(void *, void *, s32, s32, void *);

extern s32 fast_dec_word_timer(void *);

extern void SpawnExplosionEffects(u8 *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float, float, float, float);

extern int coll_process_hit(void *, s32, s32, void *, float);

extern void vec_turn_toward_target(void *, void *, void *, void *, void *, void *, float, float, float, float);

/* EE ABI: retain integer and float argument order within their register banks. */
extern void *part_spawn_gravity_fade(void *, void *, s32, s32, s32, s32, s32, float, float, float, s32);

/* Updates a homing shot: steers it toward its target moby or point and leaves a trail. It
   explodes and damages when it hits something, and is removed without that when its timer runs
   out or it goes below zero on any axis. */
void homing_l22_shot_update(Moby *moby) {
    float up[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float rotation_matrix[12] __attribute__((aligned(16)));
    float align_quat[4] __attribute__((aligned(16)));
    float unit_up[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    L22Rec damage;
    DobboOrbitHomingShotVars *pvars;
    u8 *hit_moby;
    u8 *struck_moby;
    float quat_length;
    float spark_size;
    s32 n;
    s32 played_special_sound;
    u16 struck_class;

    moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    pvars = moby->pvars;
    gravity_get_up_direction(moby->position, up, 0);
    ApproachValue(&pvars->unk_1C, 2.3333335f, 0.055555556f);
    vec_scale_to_length(vel, moby->rot_rows, pvars->unk_1C);
    vec_scale_to_length(unit_up, up, 1.0f);
    FastVecCross(align_quat, moby->rot_rows[2], unit_up);
    FastVecScale(align_quat, align_quat, g_homing_l22_shot_quat_scale * 0.5f);
    quat_length = FastVecLength(align_quat);
    align_quat[3] = -square_root(1.0f - quat_length * quat_length);
    quaternion_to_rotation_basis(align_quat, rotation_matrix);
    multiply_matrix3x3(moby->rot_rows, rotation_matrix, moby->rot_rows);
    if (pvars->unk_18 != 0) {
        if (((u8 *)pvars)[0x28] != 0) {
            FastVecScale(c, ((u8 *)pvars->unk_18) + 0xE0, g_homing_shot_offset_scale);
            FastVecAdd(b, ((u8 *)pvars->unk_18) + 0x10, c);
            vec_turn_toward_target(moby->position, moby->rot_rows, b, (u8 *)pvars + 0x20, up, a,
                              g_homing_shot_turn_a, g_homing_shot_turn_b, 0.0f, g_homing_shot_limit_b);
            vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
            FastVecScale(vel, moby->rot_rows, pvars->unk_1C);
        } else if (((u8 *)pvars)[0x29] != 0) {
            if (pvars->timer < 0x91) {
                FastVecSub(a, moby->position, pvars->target);
                if (FastVecDot(a, vel) < 0.0f) {
                    vec_turn_toward_target(moby->position, moby->rot_rows, pvars->target, (u8 *)pvars + 0x20, up, b,
                                      g_homing_shot_turn_a, g_homing_shot_turn_b, 0.0f, g_homing_shot_limit_a);
                    vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
                    FastVecScale(vel, moby->rot_rows, pvars->unk_1C);
                }
            }
        } else {
            FastVecScale(vel, pvars->unk_30, pvars->unk_1C);
            vec_scale_to_length(a, vel, 1.0f);
            qcopy(moby->rot_rows, a);
        }
    }
    qcopy(b, moby->position);
    FastVecScale(c, vel, 0.7f);
    spark_size = math_random_float_range(0.1f, 0.3f);
    n = math_random_int_below(0xFF);
    vec_random_direction(a, 0.0f, 0.1f);
    FastVecAdd(a, a, b);
    part_spawn_gravity_fade(a, g_effect_position_params, 0xF, 0x808080, n, 0x20, 0, spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
    FastVecAdd(b, b, c);
    qcopy(a, moby->position);
    FastVecAdd(moby->position, moby->position, vel);
    if (moby->position[0] < 0.0f || moby->position[1] < 0.0f || moby->position[2] < 0.0f) {
        DeleteMoby(moby);
        return;
    }
    damage.source = moby;
    damage.flags = 0x8B0003;
    damage.f1C = g_homing_shot_params[0];
    damage.f20 = 0;
    damage.b18 = 3;
    damage.b19 = 3;
    damage.h1A = (u16)moby->oclass;
    if (moby->unk_BC == 0 && CollLine(a, moby->position, 0x10, pvars->unk_10, &damage) != 0) {
        hit_moby = g_collision_l22_result.f18;
        if (hit_moby != 0) {
            if (hit_moby != moby->parent) {
                moby->unk_BC = 2;
                qcopy(moby->position, &g_collision_l22_result.f20);
            }
        } else if (g_collision_l22_result.f1C > 0) {
            moby->unk_BC = 1;
            qcopy(moby->position, &g_collision_l22_result.f20);
        }
        played_special_sound = 0;
        struck_moby = g_collision_l22_result.f18;
        if (struck_moby != 0) {
            struck_class = *(u16 *)(struck_moby + 0xAA);
            if (struck_class == 0xF7E || struck_class == MOBY_CLASS_MOTHERSHIP_BOSS_PART || (s16)struck_class == 0x120F) {
                PlayMobySound(2, 0, moby);
                played_special_sound = 1;
            }
        }
        if (played_special_sound == 0) {
            PlayMobySound(0, 0, moby);
        }
    } else if (fast_dec_word_timer((u8 *)pvars + 0x14) != 0) {
        DeleteMoby(moby);
        return;
    }
    if (moby->unk_BC != 0) {
        SpawnExplosionEffects(moby, g_effect_position_params, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
                      0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(moby->position, 0, pvars->unk_10, &damage, 2.0f);
        DeleteMoby(moby);
    }
}
