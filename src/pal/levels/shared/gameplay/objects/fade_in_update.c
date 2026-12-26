#include "common.h"
#include "pvars/in.h"
#include "structs/moby.h"
#include "game/moby.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);

/* Updates a simple object that waits, then fades in and out while it is active (PAL). */
void fade_in_update_pal(Moby *obj) {
    InVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit(obj, 0x04010000, 0) != 0 && vars->unk_00 == 0)
            moby_set_state(obj, 2, -1);
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(obj, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        DeleteMoby(obj);
        break;
    }
}
