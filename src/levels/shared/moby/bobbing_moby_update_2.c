#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    f32 f60;
    f32 f64;
    f32 f68;
} State;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;


extern void part_spawn_sparkle_drift(Moby *a0);
extern float g_bobbing_scale_factor __attribute__((sda));
extern float g_bobbing_base_offset __attribute__((sda));
extern float g_bobbing_amplitude __attribute__((sda));
extern float g_spin_rate_w __attribute__((sda));
extern int g_random_effect_chance __attribute__((sda));
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern int math_random_int_below(int);
extern void gfx_draw_glow_rings(Moby *);

/* Keeps a moby bobbing up and down and turning toward its target angles while it is in its running state. */
void bobbing_l01_moby_update_2(Moby *moby)
{
    State *vars = moby->pvars;
    float bob_sine;

    moby->scale = ((Class *)moby->pclass)->f24 * g_bobbing_scale_factor;

    if (moby->state == 1) {
        bob_sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->f18 + g_bobbing_base_offset + g_bobbing_amplitude * bob_sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->f68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->f64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->f60);
        moby->rot[3] = FastAddRotations(moby->rot[3], 0.0002908882452175021f * g_spin_rate_w);
    }

    gfx_draw_glow_rings(moby);
    if (math_random_int_below(g_random_effect_chance) == 0)
        part_spawn_sparkle_drift(moby);
}
