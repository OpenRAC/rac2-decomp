#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
/* lightning_update_arcs_pal, the PAL copy of lightning_update_arcs: the same C, where scale g_lightning_arc_periods[i]. */
/* lightning_update_arcs_pal: a unit of its own for -frac2-qcopy -frac2-qcopy-barrier. */
#include "pvars/blitz_cannon.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern short g_lightning_arc_timers[] MACRO_ADDR;
extern short g_lightning_arc_alphas[] MACRO_ADDR;
extern short g_lightning_arc_periods[] MACRO_ADDR;
extern short g_lightning_arc_midpoints[] MACRO_ADDR;
/* Six strips of five points; _1 names the same table where a loop reads the point before j. */
extern Vec4 g_lightning_arc_points[][5], D_L00_00247310_1[][5];
extern CameraSystem g_camera_l00;
extern float g_lightning_arc_scale __attribute__((sda));
void lightning_update_arcs_pal(Moby *object)
{
    Vec4 local, direction, position, eye, delta[5];
    BlitzCannonVars *data = object->pvars;
    int i, j;
    int shortArc;
    float angle, turn, sign, ratio;
    float scale;
    if (data->arc_frames == 0) return;
    qcopy(&direction, data->shot_direction);
    for (i = 0; i < 6; i++) {
        scale = g_lightning_arc_scale;
        qcopy(&position, data->muzzle_position);
        if (FastDecTimer(&g_lightning_arc_timers[i])) {
            g_lightning_arc_alphas[i] = 0;
            if (i < 4) {
                g_lightning_arc_timers[i] = PAL_FRAMES(g_lightning_arc_periods[i]);
                turn = math_random_signed_float_range(DEG(20), DEG(80));
                angle = math_random_float_range(-DEG(60), DEG(10));
                FastVecScale(&local, &direction, scale);
                math_apply_axis_rotation_to_quat(&local, &local, g_hero.basis[1], angle);
                math_apply_axis_rotation_to_quat(&local, &local, g_hero.basis[2], turn);
                qcopy(g_lightning_arc_points[i], &position);
                FastVecAdd(&g_lightning_arc_points[i][1], &position, &local);
                sign = 1.0f;
                for (j = 2; j < 5; j++) {
                    FastVecSub(&eye, &D_L00_00247310_1[i][j - 1], g_camera_l00.pos);
                    angle = math_random_float_range(DEG(10), DEG(55)) * sign;
                    sign = -sign;
                    math_apply_axis_rotation_to_quat(&local, &local, &eye, angle);
                    FastVecAdd(&g_lightning_arc_points[i][j], &D_L00_00247310_1[i][j - 1], &local);
                }
            }
        } else {
            shortArc = i < 4;
            for (j = 1; j < 5; j++) {
                FastVecSub(&delta[j], &g_lightning_arc_points[i][j], &D_L00_00247310_1[i][j - 1]);
                delta[j].f[0] += math_random_signed_float_range(0, 0.1f);
                delta[j].f[1] += math_random_signed_float_range(0, 0.1f);
                delta[j].f[2] += math_random_signed_float_range(0, 0.1f);
            }
            qcopy(g_lightning_arc_points[i], &position);
            for (j = 1; j < 5; j++)
                FastVecAdd(&g_lightning_arc_points[i][j], &D_L00_00247310_1[i][j - 1], &delta[j]);
            if (g_lightning_arc_timers[i] > g_lightning_arc_midpoints[i]) {
                ratio = IntToFloat(g_lightning_arc_timers[i] - g_lightning_arc_midpoints[i]) / IntToFloat(12);
                {
                float alphaScale = 32.0f;
                if (!shortArc) alphaScale = 255.0f;
                g_lightning_arc_alphas[i] = FloatToInt((1.0f - ratio) * alphaScale);
                }
            } else {
                ratio = IntToFloat(g_lightning_arc_midpoints[i] - g_lightning_arc_timers[i]) / IntToFloat(12);
                g_lightning_arc_alphas[i] = FloatToInt((1.0f - ratio) * 32.0f);
            }
        }
    }
}
