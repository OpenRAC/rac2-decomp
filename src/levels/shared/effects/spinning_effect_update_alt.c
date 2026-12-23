#include "common.h"

extern char g_hero_state[], g_spawn_point[];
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
extern void cam_compute_view_direction(void *, void *, int);
extern void vec_negate_and_forward(void *, void *, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void set_identity_rotation_rows(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void arena_push_point_out(void *, float);
extern void moby_mark_spawned(void *);
extern int snd_start_in_slot(int, int, int);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern int CollLine(void *, void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void part_emit_spark_burst_alt(void *, void *, int, int);

/* Per-frame update for moby class 3645: spins and shrinks the effect, keeps it near the player or its owner, sprays particles, and removes it when its timer runs out. */
void spinning_effect_update_alt(char *moby) {
    float scratch_vector[4] __attribute__((aligned(16)));
    /* The matrix and scale workspace is reused for the late collision vectors. */
    union {
        struct { float matrix[12], a[4], b[4], scale[12]; } early;
        struct { float trace[4], random[4], a[4], b[4]; } late;
    } scratch __attribute__((aligned(16)));

    char *pvars = *(char **)(moby + 0x68);
    float step;
    unsigned int age;
    if (flag_set_first_pending(moby) && *(u8 *)(moby + 0x20) == 16)
        snd_start_in_slot(18, 0, 0);
    if (*(u8 *)(moby + 0x31)) {
        float player_distance = fast_vec_dist(g_hero_state + 0x80, moby + 0x10);
        float far_distance = g_pickup_pull_distance;
        *(float *)(pvars + 0x44) = player_distance;
        if (player_distance >= far_distance)
            *(u8 *)(moby + 0x23) = 127;
    }
    else *(float *)(pvars + 0x44) = 2000.0f;
    if (*(u8 *)(moby + 0x20) == 0) {
        qzero(scratch_vector);
        scratch_vector[2] = 0.018907736986875534f;
        euler_rotation_basis(scratch.early.matrix, scratch_vector);
        multiply_matrix3x3(moby + 0xc0, moby + 0xc0, scratch.early.matrix);
        cam_compute_view_direction(moby + 0x10, pvars + 0x10, 0);
        vec_negate_and_forward(moby + 0xc0, pvars + 0x10, 0);
    }
    else {
        qzero(scratch_vector);
        scratch_vector[2] = ((45.0f - (float)*(u16 *)(moby + 0x96)) * 22.0f + 155.0f)
                 * 0.0002908882452175021f;
        euler_rotation_basis(scratch.early.matrix, scratch_vector);
        if (flag_set_first_pending(moby)) *(u8 *)(moby + 0x23) = 127;
        if (*(u8 *)(moby + 0x23) >= 3) --*(u8 *)(moby + 0x23);
        if (*(u8 *)(moby + 0x23) >= 11 && *(u8 *)(moby + 0x20) == 16) {
            switch (*(u16 *)(moby + 0x96) & 3) {
            case 0:
                FastVecScale(scratch.early.a, moby + 0xc0, -g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby + 0x10);
                FastVecScale(scratch.early.b, moby + 0xd0, -g_spin_effect_offset_a);
                break;
            case 1:
                FastVecScale(scratch.early.a, moby + 0xc0, g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby + 0x10);
                FastVecScale(scratch.early.b, moby + 0xd0, g_spin_effect_offset_a);
                break;
            case 2:
                FastVecScale(scratch.early.a, moby + 0xd0, g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby + 0x10);
                FastVecScale(scratch.early.b, moby + 0xc0, g_spin_effect_offset_a);
                break;
            case 3:
                FastVecScale(scratch.early.a, moby + 0xd0, -g_spin_effect_offset_b);
                FastVecAdd(scratch.early.a, scratch.early.a, moby + 0x10);
                FastVecScale(scratch.early.b, moby + 0xc0, -g_spin_effect_offset_a);
                break;
            }
            part_emit_spark_burst_alt(scratch.early.a, scratch.early.b, g_spin_effect_spark_count, 0);
        }
        step = 0.02222222276031971f;
        set_identity_rotation_rows(scratch.early.scale);
        scratch.early.scale[0] = scratch.early.scale[5] = scratch.early.scale[10] =
            (45.0f - (float)*(u16 *)(moby + 0x96) * step) * (g_spin_effect_rate * step);
        multiply_matrix3x3(scratch.early.matrix, scratch.early.scale, scratch.early.matrix);
        multiply_matrix3x3(moby + 0xc0, moby + 0xc0, scratch.early.matrix);
        if (*(u16 *)(moby + 0x96) >= 46) {
            moby_mark_spawned(moby);
            return;
        }
        if (*(u8 *)(moby + 0x20) == 16) {
            qcopy(moby + 0x10, g_hero_state + 0x80);
            cam_compute_view_direction(moby + 0x10, pvars + 0x10, 0);
            vec_negate_and_forward(moby + 0xc0, pvars + 0x10, 0);
            vec_scale_to_length(scratch.early.a, pvars + 0x10, -((float)*(u16 *)(moby + 0x96) * step) * 7.5f);
            FastVecAdd(moby + 0x10, moby + 0x10, scratch.early.a);
        }
        else {
            qcopy(moby + 0x10, g_spin_effect_target_moby + 0x10);
            cam_compute_view_direction(moby + 0x10, pvars + 0x10, 0);
            vec_negate_and_forward(moby + 0xc0, pvars + 0x10, 0);
            vec_scale_to_length(scratch.early.a, pvars + 0x10, -((float)*(u16 *)(moby + 0x96) * step) * 7.5f);
            FastVecAdd(moby + 0x10, moby + 0x10, scratch.early.a);
        }
    }
    age = *(u16 *)(moby + 0x96);
    if (age <= 65534) *(u16 *)(moby + 0x96) = age + 1;
    else *(u16 *)(moby + 0x96) = 0;
    if (*(short *)(pvars + 0x2a) != 0 && (*(u16 *)(moby + 0x96) & 31) == 0) {
        FastVecScale(scratch_vector, pvars + 0x10, 6.0f);
        FastVecScale(scratch.late.trace, pvars + 0x10, -3.0f);
        FastVecAdd(scratch_vector, scratch_vector, moby + 0x10);
        FastVecAdd(scratch.late.trace, scratch.late.trace, moby + 0x10);
        if (CollLine(scratch.late.trace, scratch_vector, 18, 0, 0)) return;
        arena_push_point_out(moby + 0x10, 0.0f);
        {
            float *side_offset = scratch.late.random;
            char *side_axis = moby + 0xc0 + math_random_int_below(2) * 16;
            float side_distance;
            if (math_random_int_below(2)) side_distance = D_L22_001AF308_gp;
            else side_distance = -g_enemy_random_scale;
            FastVecScale(side_offset, side_axis, side_distance);
            FastVecAdd(moby + 0x10, moby + 0x10, scratch.late.random);
        }
        arena_push_point_out(moby + 0x10, 0.0f);
        FastVecScale(scratch.late.a, pvars + 0x10, 3.0f);
        FastVecScale(scratch.late.b, pvars + 0x10, -3.0f);
        FastVecAdd(scratch.late.a, scratch.late.a, moby + 0x10);
        FastVecAdd(scratch.late.b, scratch.late.b, moby + 0x10);
        if (CollLine(scratch.late.b, scratch.late.a, 18, 0, 0))
            qcopy(moby + 0x10, g_spawn_point);
        *(short *)(pvars + 0x2a) = 0;
    }
}
