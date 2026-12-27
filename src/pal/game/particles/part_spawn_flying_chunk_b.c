#include "common.h"
#include "moby_classes.h"
#include "pvars/falling_chunk.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"


/* Creates a flying chunk moby at data, moving by source, with random spin; starts fully opaque
   and half size (PAL: same as USA v1.01). */
char *part_spawn_flying_chunk_b_pal(int id, void *data, void *source)
{
    Moby *moby = CreateMoby(MOBY_CLASS_FALLING_CHUNK);
    FallingChunkVars *vars;
    int always;

    if (moby != 0) {
        vars = moby->pvars;
        vars->owner = id;
        vec_copy(moby->position, data);
        vec_copy(vars->velocity, source);
        vars->unk_10 = 0;
        vars->pitch_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        vars->yaw_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        moby->state = 0;
        always = 0xFF;
        moby->draw_dist = always;
        moby->update_dist = always;
        moby->scale *= 0.5f;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
