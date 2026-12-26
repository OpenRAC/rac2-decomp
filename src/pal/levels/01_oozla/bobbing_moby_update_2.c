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
extern void part_spawn_sparkle_drift_pal(Moby *a0);
extern float g_collectible_height_scale __attribute__((sda));
extern float g_bob_base_height __attribute__((sda));
extern float g_bob_l01_amplitude __attribute__((sda));
extern float g_bolt_bob_spin_speed __attribute__((sda));
extern int g_sparkle_chance __attribute__((sda));
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern int math_random_int_below(int);
extern void gfx_draw_glow_rings_pal(Moby *);

extern float g_class_float_scale __attribute__((sda));
extern float g_class_float_base __attribute__((sda));
extern float g_bobbing_amplitude __attribute__((sda));
extern float g_class_rotation_scale __attribute__((sda));
extern int g_class_random_range __attribute__((sda));

/* Bobbing moby update: sizes the moby, bobs and spins it, redraws its glow rings and sometimes spawns a sparkle (PAL copy). */
void bobbing_l01_moby_update_2_pal(Moby *moby)
{
    State *vars = moby->pvars;
    float sine;

    moby->scale = ((Class *)moby->pclass)->f24 * g_class_float_scale;

    if (moby->state == 1) {
        sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->f18 + g_class_float_base + g_bobbing_amplitude * sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->f68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->f64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->f60);
        moby->rot[3] = FastAddRotations(moby->rot[3], 0.0003490659f * g_class_rotation_scale);
    }

    gfx_draw_glow_rings_pal(moby);
    if (math_random_int_below(g_class_random_range) == 0)
        part_spawn_sparkle_drift_pal(moby);
}


