#include "common.h"
#include "structs/flight_motion.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"

typedef struct {
    u8 pad00[0x268];
    f32 phase;
} PulsingLightGroupVars2;


extern u16 *g_moby_group_lists_l10[];
extern Moby *g_moby_pool_start_l10[] __attribute__((sda));

/* Draw a pulsing glow at every live moby of this moby's group. */
void pulsing_light_draw_group_glows(Moby *moby)
{
    f32 glow_pos[4] __attribute__((aligned(16)));
    u16 *first = g_moby_group_lists_l10[moby->group];
    u16 *list;
    Moby *target;
    PulsingLightGroupVars2 *vars;
    u32 color;

    if (first != 0) {
        list = first;
        do {
            target = &g_moby_pool_start_l10[0][*list & 0x7FFF];
            if (moby_get_flight_motion(target)->is_active != 0) {
                vars = target->pvars;
                FastVecScale(glow_pos, target->rot_rows[0], 0.25f);
                FastVecAdd(glow_pos, target->position, glow_pos);
                color = (FloatToInt((FastCos(vars->phase) + 1.0f) * 0.5f * 64.0f) << 24) | 0x63B4FF;
                gfx_draw_billboard_quad(glow_pos, 0x31, color, 1, 7.5f, 2.0f, math_random_angle());
            }
        } while ((s16)*list++ >= 0);
    }
}
