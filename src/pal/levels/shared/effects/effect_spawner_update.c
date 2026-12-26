#include "common.h"
#include "pvars/effect_spawner4769.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/particles.h"


/* Moby.state of the moby below. */
enum BreakableState {
    BREAKABLE_STARTS = 0,
    BREAKABLE_WAITS = 1, /* for a hit */
    BREAKABLE_BREAKS = 2
};

/* The hit that waits for a moby, when it has one of the flags; else 0. */

extern f32 g_l07_spawner_piece_lifetime_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_size_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_velocity_range[2] __attribute__((sda));

/* Updates a moby that breaks (class 4769): it waits for a hit, then flies into pieces and is deleted. */
void effect_l07_spawner_update_pal(Moby *moby_arg)
{
    Moby *moby = moby_arg;
    EffectSpawner4769Vars *vars = moby->pvars;

    switch (moby->state) {
    case BREAKABLE_STARTS:
        moby_set_state(moby, BREAKABLE_WAITS, -1);
        break;
    case BREAKABLE_WAITS:
        if (moby_get_hit(moby, 0x04010000, 0) == 0) {
            goto done;
        }
        if (vars->is_blocked == 0) {
            moby_set_state(moby, BREAKABLE_BREAKS, -1);
        }
done:
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case BREAKABLE_BREAKS:
        PlayMobySound(0, 0, moby);
        part_explode_object_into_pieces(moby, g_l07_spawner_piece_velocity_range, g_l07_spawner_piece_size_range,
                                        g_l07_spawner_piece_lifetime_range, 0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        DeleteMoby(moby);
        break;
    }
}
