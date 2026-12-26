#include "common.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"

#include "pvars/burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern float g_burst_piece_param_a __attribute__((sda));
extern float g_burst_piece_param_b __attribute__((sda));
extern float g_burst_piece_param_c __attribute__((sda));

/* a moby's three states: idle, waiting for its model, and burst */
void burst_update(Moby *moby)
{
    BurstVars *vars = moby->pvars;
    float vec[4] __attribute__((aligned(16)));

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (vars->unk_00 == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(VecQuad *)vec = 0;
        vec[2] = 7.0f;
        FastVecAdd(vec, moby->position, vec);
        SpawnExplosion(vec, 0.75f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        part_explode_object_into_pieces(moby, &g_burst_piece_param_c, &g_burst_piece_param_b, &g_burst_piece_param_a,
                          0xFFFF, 0, -1, 7, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts(moby, 5, 4.0f);
        moby_l00_spawn_child(moby, 0x12A0, 0);
        DeleteMoby(moby);
        break;
    }
}
