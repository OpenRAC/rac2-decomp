#include "names.h"
/* func_PAL_L22_00401BA0, the PAL copy of func_L22_003FD2D8: the same C, where rename func_L22_003FD958 becomes func_PAL_L22_00402258; wrap D_L22_001B0D48 (({e}) * 1.2f); wrap D_L22_001B0D48 (({e}) * 1.2f); wrap D_L22_001B0D48 (({e}) * 1.2f); wrap D_L22_001B0D48 (({e}) * 1.2f). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningEffect2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0xA];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ u8 pad_2C[0x18];
    /* 0x44 */ f32 player_distance;
} SpinningEffect2Vars;

extern char g_spawn_point[];
extern float g_pickup_pull_distance;
extern float g_enemy_random_scale;
extern float D_L22_001AF308_gp SDATA(D_L22_001AF308);
extern float g_spin_effect_rate __attribute__((sda));
extern float g_spin_effect_offset_a __attribute__((sda));
extern float g_spin_effect_offset_b __attribute__((sda));
extern int g_spin_effect_spark_count __attribute__((sda));
extern char *g_spin_effect_target_moby __attribute__((sda));
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_negate_and_forward(void *, void *, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void set_identity_rotation_rows(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void arena_push_point_out(void *, float);
extern void DeleteMoby(void *);
extern int snd_start_in_slot(int, int, int);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern int CollLine(void *, void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void part_emit_spark_burst_alt_pal(void *, void *, int, int);

/* Updates a spinning effect moby (alternate type): spins and shrinks its matrix, sprays sparks, follows the hero or its target, and nudges itself out of walls (PAL: 50 Hz timings). */
void spinning_effect_update_alt_pal(Moby *moby) {
    float rot[4] __attribute__((aligned(16)));
    /* The matrix and scale workspace is reused for the late collision vectors. */
    union {
        struct { float matrix[12], a[4], b[4], scale[12]; } early;
        struct { float trace[4], random[4], a[4], b[4]; } late;
    } scratch __attribute__((aligned(16)));

    SpinningEffect2Vars *ctl = moby->pvars;
    float step;
    unsigned int count;
    if (flag_set_first_pending(moby) && moby->state == 16)
        snd_start_in_slot(18, 0, 0);
    if (moby->in_view) {
        float d = fast_vec_dist(g_hero.motion.pos, moby->position);
        float threshold = g_pickup_pull_distance;
        ctl->player_distance = d;
        if (d >= threshold)
            moby->alpha = 127;
    }
    else ctl->player_distance = 2000.0f;
    if (moby->state == 0) {
        qzero(rot);
        rot[2] = 0.022689285f;
        euler_rotation_basis(scratch.early.matrix, rot);
        multiply_matrix3x3(moby->rot_rows, moby->rot_rows, scratch.early.matrix);
        gravity_get_up_direction(moby->position, ctl->unk_10, 0);
        vec_negate_and_forward(moby->rot_rows, ctl->unk_10, 0);
    }
    else {
        qzero(rot);
        rot[2] = ((37.0f - (float)moby->state_time) * 22.0f + 155.0f)
                 * 0.0003490659f;
        euler_rotation_basis(scratch.early.matrix, rot);
        if (flag_set_first_pending(moby)) moby->alpha = 127;
        if (moby->alpha >= 3) --moby->alpha;
        if (moby->alpha >= 11 && moby->state == 16) {
            switch (moby->state_time & 3) {
            case 0:
                FastVecScale(scratch.early.a, moby->rot_rows, -g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby->position);
                FastVecScale(scratch.early.b, moby->rot_rows[1], -((g_spin_effect_offset_a) * 1.2f));
                break;
            case 1:
                FastVecScale(scratch.early.a, moby->rot_rows, g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby->position);
                FastVecScale(scratch.early.b, moby->rot_rows[1], ((g_spin_effect_offset_a) * 1.2f));
                break;
            case 2:
                FastVecScale(scratch.early.a, moby->rot_rows[1], g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby->position);
                FastVecScale(scratch.early.b, moby->rot_rows, ((g_spin_effect_offset_a) * 1.2f));
                break;
            case 3:
                FastVecScale(scratch.early.a, moby->rot_rows[1], -g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby->position);
                FastVecScale(scratch.early.b, moby->rot_rows, -((g_spin_effect_offset_a) * 1.2f));
                break;
            }
            part_emit_spark_burst_alt_pal(scratch.early.a, scratch.early.b, g_spin_effect_spark_count, 0);
        }
        step = 0.027027028f;
        set_identity_rotation_rows(scratch.early.scale);
        scratch.early.scale[0] = scratch.early.scale[5] = scratch.early.scale[10] =
            (37.0f - (float)moby->state_time * step) * (g_spin_effect_rate * step);
        multiply_matrix3x3(scratch.early.matrix, scratch.early.scale, scratch.early.matrix);
        multiply_matrix3x3(moby->rot_rows, moby->rot_rows, scratch.early.matrix);
        if (moby->state_time >= 38) {
            DeleteMoby(moby);
            return;
        }
        if (moby->state == 16) {
            qcopy(moby->position, g_hero.motion.pos);
            gravity_get_up_direction(moby->position, ctl->unk_10, 0);
            vec_negate_and_forward(moby->rot_rows, ctl->unk_10, 0);
            vec_scale_to_length(scratch.early.a, ctl->unk_10, -((float)moby->state_time * step) * 7.5f);
            FastVecAdd(moby->position, moby->position, scratch.early.a);
        }
        else {
            qcopy(moby->position, g_spin_effect_target_moby + 0x10);
            gravity_get_up_direction(moby->position, ctl->unk_10, 0);
            vec_negate_and_forward(moby->rot_rows, ctl->unk_10, 0);
            vec_scale_to_length(scratch.early.a, ctl->unk_10, -((float)moby->state_time * step) * 7.5f);
            FastVecAdd(moby->position, moby->position, scratch.early.a);
        }
    }
    count = moby->state_time;
    if (count <= 65534) moby->state_time = count + 1;
    else moby->state_time = 0;
    if (ctl->unk_2A != 0 && (moby->state_time & 31) == 0) {
        FastVecScale(rot, ctl->unk_10, 6.0f);
        FastVecScale(scratch.late.trace, ctl->unk_10, -3.0f);
        FastVecAdd(rot, rot, moby->position);
        FastVecAdd(scratch.late.trace, scratch.late.trace, moby->position);
        if (CollLine(scratch.late.trace, rot, 18, 0, 0)) return;
        arena_push_point_out(moby->position, 0.0f);
        {
            float *random = scratch.late.random;
            char *dir = (char *)moby + 0xc0 + math_random_int_below(2) * 16;
            float f;
            if (math_random_int_below(2)) f = D_L22_001AF308_gp;
            else f = -g_enemy_random_scale;
            FastVecScale(random, dir, f);
            FastVecAdd(moby->position, moby->position, scratch.late.random);
        }
        arena_push_point_out(moby->position, 0.0f);
        FastVecScale(scratch.late.a, ctl->unk_10, 3.0f);
        FastVecScale(scratch.late.b, ctl->unk_10, -3.0f);
        FastVecAdd(scratch.late.a, scratch.late.a, moby->position);
        FastVecAdd(scratch.late.b, scratch.late.b, moby->position);
        if (CollLine(scratch.late.b, scratch.late.a, 18, 0, 0))
            qcopy(moby->position, g_spawn_point);
        ctl->unk_2A = 0;
    }
}
