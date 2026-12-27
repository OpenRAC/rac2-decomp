#include "common.h"
#include "pvars/lightning_beam.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/math.h"
/*
 * lightning_beam_build_pal, the PAL copy of lightning_beam_build: the same C, with the 50 Hz scale
 * on the duration bounds and the spark counts, 0.02f for 1.0f/60.0f, and the position w store
 * ahead of the bounds. As a struct member it cannot alias those fixed globals, so the
 * bounds load after the first division trap.
 * RAC1 counterpart: plasmabot.c start_vendor_beam_pulse.
 */
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
} LightningBeamBuildFrame;

extern int g_lightning_beam_low_value __attribute__((sda)),g_lightning_beam_high_value __attribute__((sda));
extern float g_lightning_beam_radius __attribute__((sda)),g_lightning_beam_jitter_speed __attribute__((sda)),g_lightning_beam_delta_w __attribute__((sda));
extern int g_lightning_beam_head_color __attribute__((sda)),g_lightning_beam_tip_color __attribute__((sda)),g_lightning_beam_start_index __attribute__((sda)),g_lightning_beam_end_index __attribute__((sda));
extern char *g_cuboids_l13 __attribute__((sda));
extern CameraSystem g_camera_l13;
/* The two spark colours as read by the second loop's unused pick. */
extern const int D_L13_001B16C0_1[], D_L13_001B16C4_1[];
/* Builds one lightning beam: a random jagged 32-point path with four side branches, then spawns trail particles along it. */
void lightning_beam_build_pal(Moby *moby) {
    LightningBeamVars *beam = moby->pvars;
    Vec4 path[32];
    Vec4 path_steps[32];
    Vec4 work, delta;
    Vec4 matrix[4];

    float length;
    int low, high, duration;
    int i = 0, j = 0, k = 0, branch = 0;

    moby->position[3] = 1.0f;
    duration = math_random_int_range(PAL_FRAMES(g_lightning_beam_low_value), PAL_FRAMES(g_lightning_beam_high_value));
    beam->fade_frames=(short)duration;
    beam->fade_length=(short)duration;
    length=math_random_float_range(4.0f,8.0f);

    for (i = 0; i < 32; i++) {
        float y_offset = IntToFloat(i);
        float last = IntToFloat(0x1F);
        float y;
        y_offset = y_offset / last;
        y_offset = (0.5f - y_offset) * length;
        if (i < 3 || i > 28) {
            vec_clear_128(&path[i]);
            vec_clear_128(&path_steps[i]);
        } else {
            {
                float radius = g_lightning_beam_radius;
                vec_random_direction(&path[i], 0.0f, radius);
            }
            vec_random_direction(&path_steps[i], 0.0f, g_lightning_beam_jitter_speed * (0.020000001f));
        }
        y = path[i].f[1];
        path[i].f[3] = 1.0f;
        path[i].f[1] = y + y_offset;
    }

    for (j = 0; j < 32; j++) {
        if (j == 0 || j == 31) {
            qcopy(&beam->points[j], &path[j]);
            qcopy(&beam->point_steps[j], &path_steps[j]);
        } else {
            FastVecAdd(&work, &path[j - 1], &path[j]);
            FastVecAdd(&work, &work, &path[j + 1]);
            FastVecScale(&beam->points[j], &work, 0.333f);
            FastVecAdd(&work, &path_steps[j - 1], &path_steps[j]);
            FastVecAdd(&work, &work, &path_steps[j + 1]);
            FastVecScale(&beam->point_steps[j], &work, 0.333f);
        }
    }

    for (branch = 0; branch < 4; branch++) {
        int start;
        float spread = g_lightning_beam_radius;
        vec_random_direction(&work, spread, spread);
        start = FloatToInt(math_random_float_range((float)branch * 6.0f, (float)(branch + 1) * 6.0f)) + 4;
        beam->branch_starts[branch] = (unsigned char)start;
        qcopy(&beam->branch_points[0][branch], &beam->points[start]);
        qcopy(&beam->branch_steps[0][branch], &beam->point_steps[start]);
        {
            char *b_col, *prev_col, *cur_col;
            prev_col = (char *)(branch * 16);
            prev_col = prev_col + (int)beam;
            prev_col = prev_col + 0x420;
            cur_col = (char *)(branch * 16);
            cur_col = cur_col + (int)beam;
            cur_col = cur_col + 0x420;
            b_col = (char *)(branch * 16);
            b_col = b_col + (int)beam;
            b_col = b_col + 0x520;
            for (k = 1; k < 4; k++) {
                vec_random_direction(&delta, 0.1f, 0.1f);
                vec_random_direction(b_col + k * 64, 0.0f, g_lightning_beam_jitter_speed * (0.020000001f));
                FastVecAdd(cur_col + k * 64, prev_col + (k - 1) * 64, &work);
                FastVecAdd(cur_col + k * 64, cur_col + k * 64, &delta);
            }
        }
    }

    if (vec_distance_xy(moby->position, g_camera_l13.pos) >= 4.0f) {
        int color;
        int l;
        LightningBeamBuildFrame *frame=(char *)((beam->idx<<7)+(int)g_cuboids_l13);
        beam->rotation[2]=frame->unk_78;
        beam->rotation[1]=frame->unk_74;
        beam->rotation[1]+=math_random_signed_float_range(0.0f,30.0f)*DEG(1);
        beam->rotation[0]=math_random_angle();
        euler_to_matrix(matrix,beam->rotation);
        qcopy(&matrix[3], moby->position);
        for (l = 0; l < 32; l += 8) {
            transform_vector(&work, &beam->points[l], matrix);
            qcopy(&delta, &beam->point_steps[l]);
            delta.f[3] = g_lightning_beam_delta_w;
            {
                int heads = math_random_int_below(2) != 0;
                color = heads ? g_lightning_beam_head_color : g_lightning_beam_tip_color;
            }
            {
                int n = PAL_FRAMES(math_random_int_below(10) + 20);
                int start = g_lightning_beam_start_index;
                int end = g_lightning_beam_end_index;
                part_spawn_trail(&work, &delta, &delta, start, end, l >> 1, 15, n, color);
            }
        }
        for (k = 0; k < 2; k++) {
            int n;
            transform_vector(&work, &beam->branch_points[3][k], matrix);
            qcopy(&delta, &beam->branch_steps[3][k]);
            delta.f[3] = g_lightning_beam_delta_w;
            {
                /* Result unused, as in RAC1's second loop. */
                int heads = math_random_int_below(2) != 0;
                color = heads ? D_L13_001B16C0_1[0] : D_L13_001B16C4_1[0];
            }
            n = PAL_FRAMES(math_random_int_below(10) + 20);
            {
                {
                int tip = g_lightning_beam_tip_color;
                int start = g_lightning_beam_start_index;
                int end = g_lightning_beam_end_index;
                part_spawn_trail(&work, &delta, &delta, start, end, beam->branch_starts[k] >> 1, 15, n, tip);
            }
            }
        }
    }
}
