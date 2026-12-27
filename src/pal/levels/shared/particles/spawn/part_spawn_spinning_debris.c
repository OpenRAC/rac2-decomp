#include "common.h"
#include "structs/moby.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "moby_classes.h"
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
    Moby *moby;
    char *vars;
    float lo;
    float hi;

    moby = CreateMoby(MOBY_CLASS_BOMB);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->in_view = 1;
        vars = moby->pvars;
        moby->state = 0;
        qcopy(moby->position, position);
        *(VecQuad *)vars = *state_vector;
        lo = -PI;
        hi = PI;
        *(int *)(vars + 0x14) = 0;
        *(int *)(vars + 0x10) = 0x19;
        *(int *)(vars + 0x18) = 0xFA;
        moby->rot[0] = math_random_float_range(lo, hi);
        moby->rot[1] = math_random_float_range(lo, hi);
        moby->rot[2] = math_random_float_range(lo, hi);
        *(int *)&moby->rot[3] = 0;
        refresh_moby_spatial_bounds(moby);
        *(int *)(vars + 0x1C) = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
