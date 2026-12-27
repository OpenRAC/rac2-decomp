#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"

/* What this file reads of the moby's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ f32 position[4];
    /* 0xA0 */ u8 unk_A0[0x20];
    /* 0xC0 */ f32 timer;
} TimerBurstVars;

extern f32 g_train_value_mid_l18[] __attribute__((sda)); /* how long the timer runs */
extern f32 g_burst_size_start __attribute__((sda)); /* the size at the start */
extern f32 g_burst_size_end[] NOT_SDA; /* the size at the end */
extern s32 g_burst_max_alpha __attribute__((sda)); /* the highest alpha */
extern f32 g_burst_quad_inset __attribute__((sda)); /* the inset */


/* Draws a flash whose size follows a timer. It fades in over the first tenth of the time and out over the rest. */
void part_emit_timer_burst(Moby *moby)
{
    TimerBurstVars *vars;
    f32 fraction;
    f32 size;
    s32 alpha;

    gfx_set_gs_register_constant();
    vars = moby->pvars;
    fraction = vars->timer / g_train_value_mid_l18[0];
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    size = math_lerp_float(g_burst_size_start, g_burst_size_end[0], fraction);
    if (fraction < 0.1f) {
        alpha = FloatToInt((f32)g_burst_max_alpha * fraction * 10.0f);
    } else {
        alpha = FloatToInt((f32)g_burst_max_alpha * (1.0f - fraction));
    }
    gfx_draw_billboard_quad_with_uv(vars->position, alpha, 0, size, g_burst_quad_inset, 0.08f);
}
