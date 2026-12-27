/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"


/* Moby.pvars of the class that is spawned here. The names are (assumed): its update function was not read. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 min_life;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 max_life;
    /* 0x1C */ s32 effect_slot;
} SpinningDebrisVars;

#define SPINNING_DEBRIS_CLASS 121


/* Spawns a piece of debris with a velocity, turned at random on all three axes. It returns the moby, or 0 when there
   is no room. */
Moby *part_spawn_spinning_debris_l00(VecQuad *position, VecQuad *velocity)
{
    Moby *moby;
    SpinningDebrisVars *vars;
    float min_angle;
    float max_angle;

    moby = CreateMoby(SPINNING_DEBRIS_CLASS);
    if (moby != 0) {
        moby->update_dist = 255;
        moby->draw_dist = 511;
        moby->in_view = 1;
        vars = moby->pvars;
        moby->state = 0;
        qcopy(moby->position, position);
        *(VecQuad *)vars->velocity = *velocity;
        min_angle = -PI;
        max_angle = PI;
        vars->unk_14 = 0;
        vars->min_life = 30;
        vars->max_life = 300;
        moby->rot[0] = math_random_float_range(min_angle, max_angle);
        moby->rot[1] = math_random_float_range(min_angle, max_angle);
        moby->rot[2] = math_random_float_range(min_angle, max_angle);
        moby->rot[3] = 0;
        refresh_moby_spatial_bounds(moby);
        vars->effect_slot = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
