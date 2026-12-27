#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/gold_bolt4688.h"
extern void part_spawn_sparkle_drift_pal(Moby *a0);
extern void gfx_draw_glow_rings_pal(Moby *);

extern float g_class_float_scale __attribute__((sda));
extern float g_class_float_base __attribute__((sda));
extern float g_bobbing_amplitude __attribute__((sda));
extern float g_class_rotation_scale __attribute__((sda));
extern int g_class_random_range __attribute__((sda));

/* Bobbing moby update: sizes the moby, bobs and spins it, redraws its glow rings and sometimes spawns a sparkle (PAL copy). */
void bobbing_moby_update_2_l01_pal(Moby *moby)
{
    GoldBolt4688Vars *vars = moby->pvars;
    float bob_sine;

    moby->scale = ((MobyClass *)moby->pclass)->scale * g_class_float_scale;

    if (moby->state == 1) {
        bob_sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->home[2] + g_class_float_base + g_bobbing_amplitude * bob_sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->unk_68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->unk_64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->unk_60);
        moby->rot[3] = FastAddRotations(moby->rot[3], PAL_SPEED(DEG_PER_SEC(1)) * g_class_rotation_scale);
    }

    gfx_draw_glow_rings_pal(moby);
    if (math_random_int_below(g_class_random_range) == 0)
        part_spawn_sparkle_drift_pal(moby);
}
