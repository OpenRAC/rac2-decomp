#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "pvars/bobbing_moby.h"


extern float g_collectible_height_scale __attribute__((sda));
extern float g_bob_base_height __attribute__((sda));
extern float g_bob_amplitude __attribute__((sda));
extern float g_bolt_bob_spin_speed __attribute__((sda));
extern int g_sparkle_chance __attribute__((sda));

/* Keeps a moby bobbing up and down and turning toward its target angles while it is in its running state. */
void bobbing_moby_update_l01(Moby *moby)
{
    BobbingMobyVars *vars = moby->pvars;
    float bob_sine;

    moby->scale = ((MobyClass *)moby->pclass)->scale * g_collectible_height_scale;

    if (moby->state == 1) {
        bob_sine = FastSin(moby->rot[3]);
        moby->position[2] = vars->unk_18 + g_bob_base_height + g_bob_amplitude * bob_sine;
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->unk_68);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->unk_64);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->unk_60);
        moby->rot[3] = FastAddRotations(moby->rot[3], DEG_PER_SEC(1) * g_bolt_bob_spin_speed);
    }

    part_draw_bolt_glow_rings(moby);
    if (math_random_int_below(g_sparkle_chance) == 0)
        part_spawn_sparkle_trail_above_ground(moby);
}
