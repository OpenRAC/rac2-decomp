#include "include_asm.h"

#include "common.h"
#include "pvars/burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int,
                              int, int, int);
extern void part_spawn_scaled_bolts_pal(void *, int, float);
extern char *moby_l00_spawn_child(void *, int, int);
extern void DeleteMoby(void *);
extern float g_burst_piece_param_a __attribute__((sda));
extern float g_burst_piece_param_b __attribute__((sda));
extern float g_burst_piece_param_c __attribute__((sda));

/* a moby's three states: idle, waiting for its model, and burst */
void burst_update_pal(Moby *moby)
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
        SpawnExplosion_pal(vec, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.75f, 20.0f, 1, 1, 0, 0);
        part_explode_object_into_pieces_pal(moby, &g_burst_piece_param_c, &g_burst_piece_param_b, &g_burst_piece_param_a,
                          0xFFFF, 0, -1, 7, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts_pal(moby, 5, 4.0f);
        moby_l00_spawn_child(moby, 0x12A0, 0);
        DeleteMoby(moby);
        break;
    }
}
