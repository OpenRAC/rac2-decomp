#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "structs/vector.h"
typedef struct {
    char pad00[0x10];
    VecQuad position;
    char state20;
    char pad21[0x30 - 0x21];
    unsigned char alpha;
    char visible;
    short timer;
    char pad34[0x68 - 0x34];
    char *vars;
    char pad6C[0xF0 - 0x6C];
    float spin[3];
    int spin_time;
} MobyView;

/* Spawns object 0x79 at A1 with the state vector A2 (the mini_nuke_projectile_spawn spawner): a random
   spin on all three axes, a 30..300 frame timer and its effect handle. */
MobyView *part_l00_spawn_spinning_debris_pal(VecQuad *position, VecQuad *state_vector)
{
    MobyView *moby;
    char *vars;
    float lo;
    float hi;

    moby = CreateMoby(0x79);
    if (moby != 0) {
        moby->alpha = 0xFF;
        moby->timer = 0x1FF;
        moby->visible = 1;
        vars = moby->vars;
        moby->state20 = 0;
        qcopy(&moby->position, position);
        *(VecQuad *)vars = *state_vector;
        lo = -PI;
        hi = PI;
        *(int *)(vars + 0x14) = 0;
        *(int *)(vars + 0x10) = 0x19;
        *(int *)(vars + 0x18) = 0xFA;
        moby->spin[0] = math_random_float_range(lo, hi);
        moby->spin[1] = math_random_float_range(lo, hi);
        moby->spin[2] = math_random_float_range(lo, hi);
        moby->spin_time = 0;
        refresh_moby_spatial_bounds(moby);
        *(int *)(vars + 0x1C) = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
