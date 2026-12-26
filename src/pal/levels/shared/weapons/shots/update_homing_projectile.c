#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateHomingProjectileVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *target;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 timer_54;
    /* 0x56 */ s16 timer_56;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ s32 sound;
    /* 0x60 */ u8 pad_60[0x10];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ void *unk_74;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ f32 unk_7C;
} UpdateHomingProjectileVars;

typedef struct {
    u8 pad0[0x18];
    char *moby;
    s32 count;
    f32 pos[4];
    f32 normal[4];
} CollResult;
extern CollResult g_collision_result __attribute__((aligned(16)));
extern u8 g_sound_state[];
extern void vec_transform_or_copy(void *, void *);
extern void FastMemZero16(void *, int);
extern int fast_dec_word_timer(void *);
extern int FastDecTimer(void *);
extern char *SelectBestTargetInCone(void *, void *, int *, float, float, void *, int, int, float, float, float, int, int);
extern char *pair_choose_owner_for_key(char *, char **, int, int *, int);
extern void KeyOwnerTableInsert(char *, char *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_steer_effect_direction(int, void *, int);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecLength(void *);
extern float FastVecDot(void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float fast_vec_dist(void *, void *);
extern float math_fabs(float);
extern int CollLine(void *, void *, int, void *, void *);
extern float math_spring_float_to_goal(float *, float, float *, float, float, float);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void seeker_apply_projectile_hit_pal(char *, char *, void *);
extern void vec_steer_toward_target(void *, char *, char *, void *, int, float, float, float);
extern void seeker_spawn_impact_sparks_pal(char *, void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float math_cosine_blend(float, float, float);
extern float *moby_get_private_value_0(char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void part_queue_ground_shadow(char *, float);
extern f32 coll_project_point_on_segment(void *, void *, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);

/* Per-frame update of a homing projectile: picks a target, steers toward it, hits things and explodes. */
void UpdateHomingProjectile_pal(Moby *moby)
{
    struct {
        float saved[4];
        union {
            struct { char *list[32]; int count, found; } search;
            struct { float dir[4], a[4], b[4], c[4], d[4], e[4]; } flight;
        } phase;
        int hitPlayer;
    } work __attribute__((aligned(16)));
    UpdateHomingProjectileVars *state = moby->pvars;
    int moved;
    char *hero;
    float magnitude;

    vec_transform_or_copy(moby->position, moby->position);
    qcopy(work.saved, moby->position);
    if (!state->target) {
        work.phase.search.count = 0;
        FastMemZero16(work.phase.search.list, 0x80);
        if (state->unk_74) {
            if (fast_dec_word_timer((char *)state + 0x78)) {
                state->target = state->unk_74;
                state->unk_74 = 0;
            }
        } else {
            char *target;
            char *hero;
            SelectBestTargetInCone(moby->position, state, &work.phase.search.count, 3.14159298f, 3.14159298f, work.phase.search.list, 0x20, 0, 8.0f, 0.0f, 0.0f, 0, 0);
            work.phase.search.found = 0;
            hero = &g_hero;
            target = pair_choose_owner_for_key(*(char **)((u8 *)hero + 0x2290), work.phase.search.list, work.phase.search.count, &work.phase.search.found, -1);
            state->target = target;
            if (!target)
                goto acquired;
            if (work.phase.search.found)
                KeyOwnerTableInsert(*(char **)((u8 *)hero + 0x2290), target, 0x11);
        }
        if (state->target) {
            moby->state = 1;
            anim_start_blended_pal(moby, 0, 0, 8);
            qcopy(state->unk_40, state);
            state->timer_54 = 17;
        }
    }
acquired:
    gravity_get_up_direction(moby->position, work.phase.flight.dir, 1);
    part_steer_effect_direction(state->unk_70, state, 0);
    switch (moby->state) {
    case 0: {
        float step;
        FastVecAdd(moby->position, moby->position, state);
        qcopy(work.phase.flight.a, moby->position);
        moved = 0;
        FastVecScale(work.phase.flight.b, work.phase.flight.dir, 0.5f);
        FastVecSub(work.phase.flight.c, moby->position, work.phase.flight.b);
        if (CollLine(work.phase.flight.a, work.phase.flight.c, 0x12, g_hero.moby, 0)) {
            FastVecSub(work.phase.flight.d, moby->position, g_collision_result.pos);
            step = 0.5f - FastVecLength(work.phase.flight.d);
            if (step > 0.080000006f)
                step = 0.080000006f;
            if (state->unk_7C < step) {
                moved = 1;
                FastVecScale(work.phase.flight.b, work.phase.flight.b, step + step);
                FastVecAdd(moby->position, moby->position, work.phase.flight.b);
                state->unk_7C = step;
            }
        }
        if (!moved && state->unk_7C != 0.0f) {
            FastVecScale(work.phase.flight.d, work.phase.flight.dir, state->unk_7C);
            FastVecAdd(moby->position, moby->position, work.phase.flight.d);
            math_spring_float_to_goal(&state->unk_7C, 0.0f, (float *)((char *)state + 0x58), 0.02f, 0.2f, 0.0f);
            if (state->unk_7C < 0.001f)
                state->unk_7C = 0.0f;
        }
        if (!snd_is_voice_playing_for_owner(moby, state->sound))
            state->sound = PlayMobySound(0, 4, moby);
        if (FastDecTimer((char *)state + 0x18)) {
            g_collision_result.moby = 0;
            seeker_apply_projectile_hit_pal(moby, state, moby->position);
            table_clear_entry_flag(state->unk_70);
            DeleteMoby(moby);
            return;
        }
        break;
    }
    case 3: {
        char *target;
        if (FastDecTimer(&state->timer_54)) {
            g_collision_result.moby = 0;
            seeker_apply_projectile_hit_pal(moby, state, moby->position);
            table_clear_entry_flag(state->unk_70);
            DeleteMoby(moby);
            return;
        }
        {
            float now = IntToFloat(state->timer_54);
            float total = IntToFloat(8);
            float ratio = now / total;
            state->unk_50 = math_cosine_blend(0.5f, 1.5f, ratio);
        }
        target = state->target;
        if (target) {
            u8 kind = *(u8 *)((u8 *)target + 0x20);
            if (kind == 0xFE)
                goto drift;
            if (kind == 0xFD)
                goto drift;
            if (!*(int *)((u8 *)target + 0x98))
                goto drift;
        }
        vec_steer_toward_target(moby->position, state, target, state->unk_30, 1, 0.02f, 0.3f, 0.0f);
    drift:
        FastVecAdd(moby->position, moby->position, state);
        break;
    }
    case 1:
        if (FastDecTimer(&state->timer_54)) {
            moby->state = 2;
            state->timer_56 = 8;
        }
        vec_steer_toward_target(moby->position, state, state->target, state->unk_30, 0, 0.04f, 0.3f, 0.0f);
        FastVecScale(state->unk_40, state->unk_40, 0.82000005f);
        FastVecAdd(moby->position, moby->position, state->unk_40);
        {
            float now = IntToFloat(state->timer_54);
            float total = IntToFloat(17);
            float ratio = now / total;
            state->unk_50 = math_cosine_blend(1.5f, 0.5f, ratio);
        }
        if (state->target) {
            FastVecSub(work.phase.flight.a, moby->position, ((char *)state->target) + 0x10);
            vec_scale_to_length(work.phase.flight.a, work.phase.flight.a, 0.10000001f);
            FastVecAdd(moby->position, moby->position, work.phase.flight.a);
        }
        break;
    case 2: {
        float half = IntToFloat(8) * 0.5f;
        float t = IntToFloat(state->timer_56) - half;
        float ratio = t / half;
        float scale;
        if (ratio < 0.0f)
            ratio = 0.0f;
        scale = ratio * 0.10000001f;
        if (state->target) {
            FastVecSub(work.phase.flight.a, moby->position, ((char *)state->target) + 0x10);
            vec_scale_to_length(work.phase.flight.a, work.phase.flight.a, scale);
            FastVecAdd(moby->position, moby->position, work.phase.flight.a);
        }
        if (FastDecTimer(&state->timer_56)) {
            moby->state = 3;
            vec_scale_to_length(state, state, 1.2f);
            if (state->target) {
                float targetScale;
                gravity_get_up_direction(moby->position, work.phase.flight.a, 1);
                targetScale = moby_get_private_value_0(((char *)state->target))[4];
                FastVecScale(work.phase.flight.b, work.phase.flight.a, targetScale);
                FastVecAdd(work.phase.flight.c, ((char *)state->target) + 0x10, work.phase.flight.b);
                state->timer_54 = ((s32)(FloatToInt(fast_vec_dist(work.phase.flight.c, moby->position) * 0.8333333f + 5.0f)) * 5 + 2) / 6;
            } else {
                state->timer_54 = 8;
            }
            if (state->sound != -1) {
                u8 *slot = g_sound_state + state->sound * 0x70;
                if (*(char **)(slot + 0x88) == moby && slot[0x74])
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            PlayMobySound(1, 0, moby);
        }
        break;
    }
    }
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f || moby->position[1] < 2.0f || moby->position[1] > 1021.0f
        || moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
        table_clear_entry_flag(state->unk_70);
        DeleteMoby(moby);
        return;
    }
    qcopy(work.phase.flight.a, moby->position);
    FastVecScale(work.phase.flight.b, work.phase.flight.dir, -2.0f);
    FastVecAdd(work.phase.flight.b, moby->position, work.phase.flight.b);
    if (CollLine(work.phase.flight.a, work.phase.flight.b, 0x12, moby, 0)) {
        float length, limit;
        FastVecSub(work.phase.flight.c, work.phase.flight.a, g_collision_result.pos);
        length = FastVecLength(work.phase.flight.c);
        if (length < 0.0001f) {
            g_collision_result.moby = 0;
            seeker_apply_projectile_hit_pal(moby, state, moby->position);
            table_clear_entry_flag(state->unk_70);
            DeleteMoby(moby);
            return;
        }
        limit = 0.030000001f;
        FastVecScale(work.phase.flight.c, work.phase.flight.c, 1.0f / length);
        FastVecAdd(work.phase.flight.d, g_collision_result.pos, work.phase.flight.c);
        FastVecSub(work.phase.flight.e, work.phase.flight.d, moby->position);
        if (FastVecDot(work.phase.flight.e, work.phase.flight.dir) > 0.0f) {
            float distance = FastVecLength(work.phase.flight.e);
            if (distance > limit)
                FastVecScale(work.phase.flight.e, work.phase.flight.e, limit / distance);
            FastVecAdd(moby->position, moby->position, work.phase.flight.e);
        }
    }
    magnitude = 1.0f;
    vec_scale_to_length(moby->rot_rows, state, magnitude);
    FastVecCross(moby->rot_rows[1], moby->rot_rows, work.phase.flight.dir);
    vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], magnitude);
    magnitude = 0.00001f;
    FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
    state->unk_20 = FastAddRotations(state->unk_20, 0.06f);
    FastVecScale(work.phase.flight.c, work.phase.flight.dir, state->unk_24);
    FastVecSub(moby->position, moby->position, work.phase.flight.c);
    state->unk_24 = FastSin(state->unk_20) * 0.15f;
    FastVecScale(work.phase.flight.c, work.phase.flight.dir, state->unk_24);
    FastVecAdd(moby->position, moby->position, work.phase.flight.c);
    moby_scale_owner_words_by_angles(moby, (char *)state + 0x28, (char *)state + 0x2C, 0.5f, 0.1f, 0.025f);
    if (math_fabs(moby->rot[0]) > magnitude) {
        math_build_axis_angle_quat(work.phase.flight.c, moby->rot_rows, moby->rot[0]);
        vec_rotate_by_quaternion(moby->rot_rows[1], moby->rot_rows[1], work.phase.flight.c);
        vec_rotate_by_quaternion(moby->rot_rows[2], moby->rot_rows[2], work.phase.flight.c);
    }
    if (math_fabs(moby->rot[1]) > magnitude) {
        math_build_axis_angle_quat(work.phase.flight.c, moby->rot_rows[1], moby->rot[1]);
        vec_rotate_by_quaternion(moby->rot_rows, moby->rot_rows, work.phase.flight.c);
        vec_rotate_by_quaternion(moby->rot_rows[2], moby->rot_rows[2], work.phase.flight.c);
    }
    work.hitPlayer = 0;
    moved = 0;
    part_queue_ground_shadow(moby, 0.2f);
    hero = &g_hero;
    if (CollLine(work.saved, moby->position, 0x10, *(char **)((u8 *)hero + 0x2290), 0)) {
        work.hitPlayer = 1;
    } else if (moby->state == 3) {
        FastVecScale(work.phase.flight.c, work.phase.flight.dir, moby_get_private_value_0(((char *)state->target))[4]);
        FastVecAdd(work.phase.flight.d, ((char *)state->target) + 0x10, work.phase.flight.c);
        coll_project_point_on_segment(work.phase.flight.e, work.saved, moby->position, work.phase.flight.d);
        if (fast_vec_dist(work.phase.flight.e, work.phase.flight.d) <= 0.5f) {
            moved = 1;
            qcopy(moby->position, work.phase.flight.e);
            g_collision_result.moby = state->target;
        }
    } else if (coll_test_point(moby->position, 0x10, *(char **)((u8 *)hero + 0x2290), 0.2f)) {
        moved = 1;
        qcopy(moby->position, g_collision_result.normal);
    }
    if (moved || work.hitPlayer) {
        seeker_apply_projectile_hit_pal(moby, state, moby->position);
        table_clear_entry_flag(state->unk_70);
        DeleteMoby(moby);
        return;
    }
    if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f || moby->position[1] < 2.0f || moby->position[1] > 1021.0f
        || moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
        table_clear_entry_flag(state->unk_70);
        DeleteMoby(moby);
        return;
    }
    FastVecScale(work.phase.flight.c, moby->rot_rows, -0.25f);
    FastVecAdd(work.phase.flight.c, work.phase.flight.c, moby->position);
    seeker_spawn_impact_sparks_pal(moby, work.phase.flight.c);
}
