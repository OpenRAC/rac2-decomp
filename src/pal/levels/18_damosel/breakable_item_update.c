#include "common.h"
#include "pvars/breakable_item.h"
#include "structs/moby.h"

extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, s32, s32);
extern void DeleteMoby(void *);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, s32, s32, s32, s32,
                              s32, s32, s32);
extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float,
                          s32, s32, s32, s32);
extern float g_item_piece_offset __attribute__((sda));
extern float g_item_piece_speed_range __attribute__((sda));
extern float g_item_piece_spread_range __attribute__((sda));

/* Breakable item: when its effect slot is hit, breaks into pieces and explodes (PAL: 50 Hz speeds). */
void breakable_item_update_pal(Moby *moby) {
    s32 state = moby->state;
    BreakableItemVars *vars = moby->pvars;
    s32 one = 1;
    switch (state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->unbreakable == 0) {
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        s32 v = 0xFFFF;
        part_explode_object_into_pieces(moby, &g_item_piece_spread_range, &g_item_piece_speed_range,
                          &g_item_piece_offset, 0xFFFF, 0, -1, 0, v, 0xFF, 0);
        SpawnExplosion(moby->position, 0, 5, 5, 5, 5, 5, 0,
                      moby->scale * 10.0f, 20.0f, one, 0, one, 0);
        DeleteMoby(moby);
        break;
    }
    }
}
