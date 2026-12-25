#include "structs/moby.h"
#include "vector_math.h"

/* What this file reads of the moby's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ f32 position[4];
    /* 0xA0 */ u8 unk_A0[0x20];
    /* 0xC0 */ f32 timer;
} TimerBurstVars;

extern f32 g_train_l18_value_mid[] __attribute__((sda)); /* how long the timer runs */
extern f32 g_burst_intensity_start __attribute__((sda)); /* the size at the start */
extern f32 g_burst_intensity_end[] NOT_SDA; /* the size at the end */
extern s32 g_burst_particle_scale __attribute__((sda)); /* the highest alpha */
extern f32 g_burst_quad_size __attribute__((sda)); /* the inset */

extern void gfx_set_gs_register_constant(void);
extern f32 math_lerp_float(f32 from, f32 to, f32 amount);
extern void gfx_draw_billboard_quad_with_uv(void *position, s32 alpha, s32 uv, f32 size, f32 inset, f32 distance);

/* Draws a flash whose size follows a timer. It fades in over the first tenth of the time and out over the rest. */
void part_emit_timer_burst(Moby *moby)
{
    TimerBurstVars *vars;
    f32 fraction;
    f32 size;
    s32 alpha;

    gfx_set_gs_register_constant();
    vars = moby->pvars;
    fraction = vars->timer / g_train_l18_value_mid[0];
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    size = math_lerp_float(g_burst_intensity_start, g_burst_intensity_end[0], fraction);
    if (fraction < 0.1f) {
        alpha = FloatToInt((f32)g_burst_particle_scale * fraction * 10.0f);
    } else {
        alpha = FloatToInt((f32)g_burst_particle_scale * (1.0f - fraction));
    }
    gfx_draw_billboard_quad_with_uv(vars->position, alpha, 0, size, g_burst_quad_size, 0.08f);
}
