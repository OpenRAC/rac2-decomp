#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/gold_bolt4688.h"
#include "game/particles.h"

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


extern float g_bobbing_scale_factor __attribute__((sda));
extern float g_bobbing_base_offset __attribute__((sda));
extern float g_bobbing_amplitude __attribute__((sda));
extern float g_spin_rate_w __attribute__((sda));
extern int g_random_effect_chance __attribute__((sda));
extern void gfx_draw_glow_rings(Moby *);

/* Keeps a moby bobbing up and down and turning toward its target angles while it is in its running state. */
void bobbing_l01_moby_update_2(Moby *moby)
{
    GoldBolt4688Vars *vars = moby->pvars;
    float bob_sine;

    moby->scale = ((Class *)moby->pclass)->f24 * g_bobbing_scale_factor;

    if (moby->state == 1) {
        bob_sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->home[2] + g_bobbing_base_offset + g_bobbing_amplitude * bob_sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->unk_68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->unk_64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->unk_60);
        moby->rot[3] = FastAddRotations(moby->rot[3], 0.0002908882452175021f * g_spin_rate_w);
    }

    gfx_draw_glow_rings(moby);
    if (math_random_int_below(g_random_effect_chance) == 0)
        part_spawn_sparkle_drift(moby);
}
