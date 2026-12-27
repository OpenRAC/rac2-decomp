#include "common.h"
#include "pvars/in.h"
#include "structs/moby.h"
#include "game/moby.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);

/* Updates a simple object that waits, then fades in and out while it is active (PAL). */
void fade_in_update_pal(Moby *a0) {
    InVars *s1 = a0->pvars;

    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_get_hit(a0, 0x04010000, 0) != 0 && s1->unk_00 == 0)
            moby_set_state(a0, 2, -1);
        a0->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(a0, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        DeleteMoby(a0);
        break;
    }
}
