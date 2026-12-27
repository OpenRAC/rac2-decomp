#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/spark_particle.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates a small spinning debris effect at a position, moving in the given direction for a given time (PAL copy). */
unsigned char *part_spawn_spinning_debris_pal(char *position, char *vector, int count, int mode, int flag)
{
    Moby *moby = CreateMoby(MOBY_CLASS_FALLING_SPARK);
    SparkParticleVars *state;
    float lo;
    float hi;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->alpha = 0x80;
        state = moby->pvars;
        set_moby_color(moby, 0x7F, 0x7F, 0x7F);
        vec_copy(moby->position, position);
        vec_copy(state->velocity, vector);
        lo = PAL_SPEED(PER_SEC(DEG(360)));
        hi = PAL_SPEED(PER_SEC(DEG(720)));
        state->spin[0] = math_random_float_range(lo, hi);
        state->spin[1] = math_random_float_range(lo, hi);
        state->timer = (short)count;
        state->unk_1A = (short)count;
        if (mode == 2) {
            mode = 1;
            state->mode = mode;
        }
        if (mode == 0)
            moby->scale *= math_random_float_range(0.5f, 0.75f);
        state->scale = moby->scale;
        moby->command = (unsigned char)(mode | (flag << 1));
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
