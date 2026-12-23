#include "common.h"

extern int func_001163B0(void);

extern int math_random_int_range(int, int);

extern void moby_set_state(void *, int, int);

extern void moby_set_animation_and_speed(void *, int, int, int);

extern int FastDecTimer(void *);

extern void gfx_update_color_fade(void *, void *);

extern void value_set_and_smooth(void *, void *, int, int, float);

/* Small data reached through $gp: these are only one instruction at -G8. */
extern unsigned short g_swamp_monster_attack_b_value __attribute__((sda));

extern unsigned short g_swamp_monster_attack_c_value __attribute__((sda));

extern unsigned short g_swamp_monster_grab_value __attribute__((sda));

extern float g_swamp_monster_smooth_target __attribute__((sda));

typedef struct SwampMonsterAttackBVars {
    char pad0[0x2DC];
    unsigned short f2DC;
} SwampMonsterAttackBVars;

typedef struct SwampMonsterAttackBMoby {
    char pad0[0x68];
    SwampMonsterAttackBVars *f68;
} SwampMonsterAttackBMoby;

/* Starts one of the Swamp Monster II attacks with a random blend time, then sets its state and timing value. */
void swamp_monster_start_attack_b(SwampMonsterAttackBMoby *moby)
{
    SwampMonsterAttackBMoby *obj = moby;
    SwampMonsterAttackBVars *vars = obj->f68;
    int blend_frames = math_random_int_range(7, 12);

    moby_set_animation_and_speed(obj, 8, 0, blend_frames);
    moby_set_state(obj, 3, 3);
    vars->f2DC = g_swamp_monster_attack_b_value;
}

typedef struct SwampMonsterAttackCVars {
    char pad0[0x2DA];
    unsigned short f2DA;
} SwampMonsterAttackCVars;

typedef struct SwampMonsterAttackCMoby {
    char pad0[0x68];
    SwampMonsterAttackCVars *f68;
} SwampMonsterAttackCMoby;

/* Starts another Swamp Monster II attack with a random blend time, then sets its state and timing value. */
void swamp_monster_start_attack_c(SwampMonsterAttackCMoby *moby)
{
    SwampMonsterAttackCMoby *obj = moby;
    SwampMonsterAttackCVars *vars = obj->f68;
    int blend_frames = math_random_int_range(9, 11);

    moby_set_animation_and_speed(obj, 13, 0, blend_frames);
    moby_set_state(obj, 2, 3);
    vars->f2DA = g_swamp_monster_attack_c_value;
}

typedef struct SwampMonsterGrabVars {
    char pad0[0x2DE];
    unsigned short f2DE;
} SwampMonsterGrabVars;

typedef struct SwampMonsterGrabMoby {
    char pad0[0x68];
    SwampMonsterGrabVars *f68;
    char pad1[0x9C - 0x6C];
    int f9C;
} SwampMonsterGrabMoby;

/* Starts the Swamp Monster II grab attack: picks a random blend time, sets the attack flags and the timing value. */
void swamp_monster_start_grab_attack(SwampMonsterGrabMoby *moby)
{
    SwampMonsterGrabMoby *obj = moby;
    SwampMonsterGrabVars *vars = obj->f68;
    int blend_frames = math_random_int_range(7, 11);

    moby_set_animation_and_speed(obj, 14, 0, blend_frames);
    moby_set_state(obj, 4, 3);
    obj->f9C = obj->f9C | 0x30;
    vars->f2DE = g_swamp_monster_grab_value;
}

typedef struct SwampMonsterClawVars {
    char pad0[0x2DC];
    unsigned short f2DC;
} SwampMonsterClawVars;

typedef struct SwampMonsterClawMoby {
    char pad0[0x68];
    SwampMonsterClawVars *f68;
} SwampMonsterClawMoby;

/* Starts a Swamp Monster II claw attack, choosing one of two animations at random. */
void swamp_monster_start_claw_attack(SwampMonsterClawMoby *moby)
{
    SwampMonsterClawMoby *obj = moby;
    SwampMonsterClawVars *vars = obj->f68;
    int anim_index = (func_001163B0() & 1) + 6;
    int blend_frames = math_random_int_range(10, 15);

    moby_set_animation_and_speed(obj, anim_index, 0, blend_frames);
    moby_set_state(obj, 1, 3);
    vars->f2DC = g_swamp_monster_attack_b_value;
}

typedef struct OwnedData {
    char pad0[0x68];
    void *f68;
} OwnedData;

typedef struct ObjectView {
    char pad0[0x68];
    OwnedData *f68;
    char pad1[0x96 - 0x6C];
    unsigned short f96;
} ObjectView;

/* Runs the Swamp Monster II's per-frame timers and counts up how long it has been alive. */
void swamp_monster_update_timers(ObjectView *moby)
{
    ObjectView *obj = moby;
    OwnedData *vars = obj->f68;

    gfx_update_color_fade(moby, (char *)vars + 0x50);
    if (obj->f96 <= 0xFFFE) {
        obj->f96 = obj->f96 + 1;
    }
    FastDecTimer((char *)vars + 0x2DE);
    FastDecTimer((char *)vars + 0x2DA);
    FastDecTimer((char *)vars + 0x2DC);
    value_set_and_smooth(obj, (char *)vars + 0x220, 10, 1, g_swamp_monster_smooth_target);
}

/* Oozla debris update. */
extern int math_fast_float_d(void *);
extern void moby_mark_spawned(void *);
extern int FloatToInt(float);
extern float FastAddRotations(float, float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fast_sin_or_cos_a(float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern float g_debris_drift_scale __attribute__((sda));
extern char g_coll_line_hit_point[];

/* Updates a falling debris piece. It drifts, tilts, bounces off walls, fades out near the end of its life and is then removed. */
void debris_l01_piece_update(char *moby)
{
    char *vars = *(char **)(moby + 0x68);
    float pos[4] __attribute__((aligned(16)));
    float saved_height, drift_scale, tilt;

    qcopy(pos, moby + 0x10);
    switch (*(unsigned char *)(moby + 0x20)) {
    case 0:
        moby_mark_spawned(moby);
        return;
    case 1:
        if (math_fast_float_d(vars + 0x30)) {
            *(unsigned char *)(moby + 0x20) = 2;
            *(int *)(vars + 0x30) = FloatToInt(10.0f);
            *(unsigned short *)(moby + 0x34) |= 0x2000;
            return;
        }
        break;
    case 2:
        if (math_fast_float_d(vars + 0x30)) {
            moby_mark_spawned(moby);
            return;
        }
        /* Fade while the removal timer runs. */
        *(unsigned char *)(moby + 0x23) = FloatToInt((float)*(int *)(vars + 0x30) * 12.8f);
        break;
    }
    *(float *)(vars + 0x40) = FastAddRotations(*(float *)(vars + 0x40), 0.034906592f);
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8),
                                           *(float *)(vars + 0x18) * math_fast_sin_or_cos_b(*(float *)(vars + 0x40)));
    *(float *)(moby + 0xF0) += (*(float *)(vars + 0x44) - *(float *)(moby + 0xF0)) * 0.02f;
    if (*(unsigned char *)(moby + 0x20) != 2) {
        tilt = math_fast_sin_or_cos_a(*(float *)(vars + 0x40)) * 0.17453295f;
        drift_scale = g_debris_drift_scale;
        *(float *)(moby + 0xF4) = tilt;
        saved_height = *(float *)(vars + 8);
        *(float *)(vars + 8) = 0.0f;
        FastVecScale(vars, vars, drift_scale);
        *(float *)(vars + 8) = saved_height;
        FastVecAdd(moby + 0x10, moby + 0x10, vars);
        *(float *)(vars + 8) -= *(float *)(vars + 0x38);
        if (*(float *)(vars + 8) < *(float *)(vars + 0x3C))
            *(float *)(vars + 8) = *(float *)(vars + 0x3C);
    } else {
        *(float *)(moby + 0xF4) += (0.17453295f - *(float *)(moby + 0xF4)) * 0.1f;
    }
    pos[2] += 1.0f;
    if (CollLine(pos, moby + 0x10, 2, moby, 0)) {
        qcopy(moby + 0x10, g_coll_line_hit_point);
        /* qzero(state + 8): retail passes a misaligned pointer here (original bug; sq ignores the low four address bits). Allowed by owner ruling (2026-11-09). */
        qzero(vars + 8);
        *(int *)(vars + 0x38) = 0;
        qzero(vars + 0x10);
        if (*(unsigned char *)(moby + 0x20) != 2) {
            *(unsigned char *)(moby + 0x20) = 2;
            *(int *)(vars + 0x30) = FloatToInt(10.0f);
            *(unsigned short *)(moby + 0x34) |= 0x2000;
        }
    }
}
