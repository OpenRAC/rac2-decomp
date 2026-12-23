#include "include_asm.h"
#include "common.h"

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

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    Class *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    State *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} ObjectView;

extern void part_spawn_sparkle_drift(ObjectView *a0);
extern float g_bobbing_scale_factor __attribute__((sda));
extern float g_bobbing_base_offset __attribute__((sda));
extern float g_bobbing_amplitude __attribute__((sda));
extern float g_spin_rate_w __attribute__((sda));
extern int g_random_effect_chance __attribute__((sda));
extern float math_fast_sin_or_cos_b(float);
extern float FastAddRotations(float, float);
extern int math_random_int_below(int);
extern void gfx_draw_glow_rings(ObjectView *);

/* Keeps a moby bobbing up and down and turning toward its target angles while it is in its running state. */
void bobbing_l01_moby_update_2(ObjectView *moby)
{
    State *vars = moby->st;
    float bob_sine;

    moby->f2C = moby->cls->f24 * g_bobbing_scale_factor;

    if (moby->b20 == 1) {
        bob_sine = math_fast_sin_or_cos_b(moby->fFC);
        moby->f18 = vars->f18 + g_bobbing_base_offset + g_bobbing_amplitude * bob_sine;
        moby->fF0 = FastAddRotations(moby->fF0, vars->f68);
        moby->fF4 = FastAddRotations(moby->fF4, vars->f64);
        moby->fF8 = FastAddRotations(moby->fF8, vars->f60);
        moby->fFC = FastAddRotations(moby->fFC, 0.0002908882452175021f * g_spin_rate_w);
    }

    gfx_draw_glow_rings(moby);
    if (math_random_int_below(g_random_effect_chance) == 0)
        part_spawn_sparkle_drift(moby);
}
