#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/spark_particle.h"
#include "structs/moby.h"
#include "structs/vector.h"

#define SPINNING_DEBRIS_CLASS 122
#define DEBRIS_SMALL 0 /* half to three quarters of its size */
#define DEBRIS_SPECIAL 2 /* like 1, but is_special is set */

/* Creates a small spinning debris effect at a position, moving in the given direction for a given time (PAL copy). */
unsigned char *part_spawn_spinning_debris_pal(char *position, char *vector, int count, int mode, int flag)
{
    Moby *moby = CreateMoby(MOBY_CLASS_FALLING_SPARK);
    SparkParticleVars *vars;
    float slowest;
    float fastest;

    if (moby != 0) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        moby->alpha = 128;
        vars = moby->pvars;
        set_moby_color(moby, 127, 127, 127);
        vec_copy(moby->position, position);
        vec_copy(vars->velocity, vector);
        slowest = PAL_SPEED(PER_SEC(DEG(360)));
        fastest = PAL_SPEED(PER_SEC(DEG(720)));
        vars->spin[0] = math_random_float_range(slowest, fastest);
        vars->spin[1] = math_random_float_range(slowest, fastest);
        vars->timer = (short)count;
        vars->unk_1A = (short)count;
        if (mode == 2) {
            mode = 1;
            vars->mode = mode;
        }
        if (mode == 0)
            moby->scale *= math_random_float_range(0.5f, 0.75f);
        vars->scale = moby->scale;
        moby->command = (unsigned char)(mode | (flag << 1));
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
