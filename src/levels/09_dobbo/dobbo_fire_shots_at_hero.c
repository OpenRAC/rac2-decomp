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

/* EE integer and FP banks retain the helper's two pointers and scale. */
extern void vec_scale_to_length(float, void *, void *);
extern float g_dobbo_shot_speed __attribute__((sda));
extern float g_dobbo_projectile_size __attribute__((sda));
extern s32 g_dobbo_shot_interval __attribute__((sda));
extern s32 g_dobbo_shot_sound __attribute__((sda));
extern u8 g_dobbo_shot_cooldown __attribute__((sda));
extern s32 g_dobbo_burst_count __attribute__((sda));
extern u16 g_dobbo_shot_delay __attribute__((sda));
extern float vec_distance_xy(char *a0, char *a1);
extern void moby_transform_joint_point(char *a0, s32 a1, void *a2);
extern void FastVecSub(float *a0, char *a1, float *a2);
extern char *projectile_l09_spawn(float *a0, char *a1, float *a2, s32 a3, s32 t0, float f12, float f13, float f14, float f15);
extern s32 PlayMobySound(s32 a0, s32 a1, char *a2);
extern s32 fast_dec_byte_timer(char *a0);

/* Shoots at the hero when he is close: picks a muzzle, fires a shot, plays a sound and then waits to reload. */
void dobbo_fire_shots_at_hero(Moby *obj) {
    ShotsAtVars *vars = obj->pvars;
    float matrix[16];
    float va[4];

    {
        if (vars->unk_42B != 0 && vec_distance_xy(vars->unk_390, ((char *)vars->unk_150) + 0x10) < 3.0f) {
            vars->unk_412 = 600;
            if (vars->unk_426 == 0 && vars->unk_428 == 0) {
                moby_transform_joint_point(obj, vars->unk_429 + 4, matrix);
                if (vars->unk_441 && vec_distance_xy(vars->unk_140, vars->unk_390) < 3.0f) {
                    FastVecSub(va, vars->unk_140, matrix + 12);
                } else {
                    FastVecSub(va, vars->unk_390, matrix + 12);
                }
                vec_scale_to_length(g_dobbo_shot_speed * 0.016666668f, va, va);
                projectile_l09_spawn(matrix + 12, obj, va, 1, 1, (float)vars->unk_34, g_dobbo_projectile_size, 1.0f, 0.5f);
                if (vars->timer % g_dobbo_shot_interval == 0)
                    PlayMobySound(g_dobbo_shot_sound, 0, obj);
                vars->unk_429 ^= 1;
                vars->timer += 1;
                vars->unk_428 = g_dobbo_shot_cooldown;
                if (g_dobbo_burst_count < vars->timer) {
                    vars->timer = 0;
                    vars->unk_426 = g_dobbo_shot_delay;
                }
            }
        } else if (vars->unk_428 == 0) {
            if (fast_dec_byte_timer(&vars->timer) == 0)
                vars->unk_428 = g_dobbo_shot_cooldown;
        }
    }
}
