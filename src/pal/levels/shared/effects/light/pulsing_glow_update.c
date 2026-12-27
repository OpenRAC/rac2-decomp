#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"

#include "pvars/pulsing_glow.h"
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern void vec_subtract_vec4_any(float *, char *, char *);
extern char g_pulsing_glow_view_origin[];
extern void *part_spawn_object_following_effect(float *, float, char *, int, float, int, int, int, int, int);

/* Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. */
void pulsing_glow_update_pal(Moby *obj) {
    float light_data[8];
    PulsingGlowVars *vars = obj->pvars;
    float intensity;
    float sum;
    float one;
    int color;

    if (vars == 0) {
        return;
    }
    switch (obj->state) {
    case 0:
        obj->update_dist = 0xFF;
        vars->phase_step = PAL_SPEED(DEG(2));
        vars->sum = 0;
        obj->state = 1;
        return;
    case 1:
        break;
    default:
        return;
    }
    sum = vars->sum + vars->phase_step;
    vars->sum = sum;
    if (sum >= (2 * PI)) {
        vars->sum = sum - (2 * PI);
    }
    one = 1.0f;
    obj->glow_color = gfx_hue_to_packed_color(0x7F, FastSin(vars->sum) * 0.5235988f + 0.5235988f);
    vec_subtract_vec4_any(light_data, g_pulsing_glow_view_origin, obj->position);
    vec_scale_to_length(light_data, light_data, one);
    intensity = FastVecDot(obj->rot_rows[0], light_data);
    if (!(intensity < 0)) {
        color = (obj->glow_color & 0xFFFFFF) | ((int)(intensity * 127.0f) << 24);
        vec_clear_128(&light_data[4]);
        part_spawn_object_following_effect(&light_data[4], 105000.0f, obj, color, one, -1, 1, 2, 0, 0xC0);
    }
}
