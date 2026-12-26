#include "names.h"
/* -mno-split-addresses keeps the absolute factor load inside the loop.
 * The interleaved placement-call prototype preserves both EE argument banks.
 */

#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

/* the level's two blend words and the scale the placement call takes, all through $gp,
 * and the absolute factor the blend call takes. */
extern f32 g_spark_lane_weight_min __attribute__((sda));

extern s32 g_spark_lane_count_scale __attribute__((sda));

extern f32 g_spark_lane_quad_size __attribute__((sda));

extern f32 g_spark_lane_weight_max NOT_SDA;

extern void gfx_set_gs_register_constant(void);

extern void gfx_draw_billboard_quad_with_uv(f32 *, f32, s32, f32, f32, s32);

extern void matrix_mul_vec3(f32 *, f32 *, u8 *);

extern void FastVecAdd(u8 *, u8 *, u8 *);

extern f32 math_lerp_float(f32, f32, f32);

extern s32 FloatToInt(f32);

/* Walk the four controller entries, transform a cleared local vector with its Z
 * component scaled by the two controller lanes, then submit a weighted placement. */
void spark_lane_draw(u8 *moby) {
    Moby *obj = moby;
    s32 i = 3;
    u8 *lane;
    u8 *ctl;
    f32 v[4];
    f32 w[4];
    f32 weight;
    f32 phase;
    s32 count;

    ctl = obj->pvars;
    gfx_set_gs_register_constant();
    lane = ctl + 0x20;
    for (; i >= 0; i--) {
        *(TI128 *)w = 0;
        w[2] = *(f32 *)(lane) * *(f32 *)(lane - 0x10);
        *(TI128 *)v = *(TI128 *)w;
        matrix_mul_vec3(v, v, obj->rot_rows);
        FastVecAdd(v, v, obj->position);
        weight = math_lerp_float(g_spark_lane_weight_min, g_spark_lane_weight_max, *(f32 *)(lane));
        phase = *(f32 *)(lane);
        if (phase < 0.1f)
            count = FloatToInt((f32)g_spark_lane_count_scale * phase * 10.0f);
        else
            count = FloatToInt((f32)g_spark_lane_count_scale * (1.0f - phase));
        gfx_draw_billboard_quad_with_uv(v, weight, count, g_spark_lane_quad_size, 0.08f, 0);
        lane += 4;
    }
}
