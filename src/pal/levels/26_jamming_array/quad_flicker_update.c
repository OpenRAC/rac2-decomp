#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"

extern void DrawDoubleLayerQuadMesh(void);
extern int g_hero_tether_enabled;
extern float g_flicker_rate __attribute__((sda));
typedef struct { float f[2]; float g[2]; } Counters;

/* Flickers a pair of quads: in state 1 it advances two counters at the flicker rate and draws the double layer quad mesh (PAL: 50 Hz timing). */
void quad_flicker_update_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    Counters *vars = moby->pvars;
    int i;
    int j;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state((unsigned char *)moby, 1, -1);
        *(int *)vars = 0;
        *(float *)((u8 *)vars + 4) = 0.5f;
        break;
    case 1:
        if (g_hero_tether_enabled != 0) {
            for (i = 0; i < 2; i = j) {
                float phase;

                j = i + 1;
                phase = vars->f[i] + g_flicker_rate * PAL_SPEED(PER_SEC(1));
                vars->f[i] = phase;
                if (1.0f < phase) {
                    phase = phase - 1.0f;
                    vars->f[i] = phase;
                    phase = vars->g[j & 1] + math_random_float_range(0.333f, 0.666f);
                    vars->g[i] = phase;
                    if (1.0f < phase) {
                        phase = phase - 1.0f;
                        vars->g[i] = phase;
                    }
                }
            }
            gfx_add_draw_callback_first((void *)DrawDoubleLayerQuadMesh, moby);
        }
        break;
    }
}
