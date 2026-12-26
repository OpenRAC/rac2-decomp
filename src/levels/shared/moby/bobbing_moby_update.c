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


extern void part_spawn_sparkle_trail_above_ground(Moby *a0);
extern float g_collectible_height_scale __attribute__((sda));
extern float g_bob_base_height __attribute__((sda));
extern float g_bob_l01_amplitude __attribute__((sda));
extern float g_bolt_bob_spin_speed __attribute__((sda));
extern int g_sparkle_chance __attribute__((sda));
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern int math_random_int_below(int);
extern void part_draw_bolt_glow_rings(Moby *);

/* Keeps a moby bobbing up and down and turning toward its target angles while it is in its running state. */
void bobbing_l01_moby_update(Moby *moby)
{
    State *vars = moby->pvars;
    float bob_sine;

    moby->scale = ((Class *)moby->pclass)->f24 * g_collectible_height_scale;

    if (moby->state == 1) {
        bob_sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->f18 + g_bob_base_height + g_bob_l01_amplitude * bob_sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->f68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->f64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->f60);
        moby->rot[3] = FastAddRotations(moby->rot[3], 0.0002908882452175021f * g_bolt_bob_spin_speed);
    }

    part_draw_bolt_glow_rings(moby);
    if (math_random_int_below(g_sparkle_chance) == 0)
        part_spawn_sparkle_trail_above_ground(moby);
}
