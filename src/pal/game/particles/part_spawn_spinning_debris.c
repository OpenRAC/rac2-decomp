#include "common.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/spark_particle.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates a small spinning debris effect at a position, moving in the given direction for a given time (PAL copy). */
unsigned char *part_spawn_spinning_debris_pal(char *position, char *vector, int count, int mode, int flag)
{
    Moby *moby = CreateMoby(0x7A);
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
        *(VecQuad *)moby->position = *(VecQuad *)position;
        *(VecQuad *)state->velocity = *(VecQuad *)vector;
        lo = 0.12566373f;
        hi = 0.25132746f;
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
