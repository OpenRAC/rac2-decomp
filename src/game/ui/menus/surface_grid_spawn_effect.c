#include "common.h"
#include "pvars/rise_fall_moby.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/ui.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

/* The address the buffer is copied from; its value differs from program to program. */
extern char g_zero_vector[];

/* Emit an effect at a sampled surface point while its timer is active. */
/* Spawns an effect at a random surface point each time the timer runs out. */
void surface_grid_spawn_effect(Moby *obj)
{
    RiseFallMobyVars *state = obj->pvars;
    Vec4 position;
    Vec4 parameters;
    float distance;

    if (!(state->surface_flags & 8)) {
        if (fast_dec_word_timer(&state->timer) != 0) {
            surface_grid_random_point(obj, &position);
            qcopy(&parameters, g_zero_vector);
            parameters.f[2] = *(f32 *)&state->speed_change;
            distance = coll_get_distance_if_in_field(&position, 4.0f);
            if (1.0f < distance)
                part_spawn_size_changing(&position, &parameters, state->life, 0x00808080, state->start_alpha, state->end_alpha, 0, state->sound_volume * 210000.0f, 0.0f, state->end_size, 3);
            state->timer = state->start_ticks;
        }
    }
}
