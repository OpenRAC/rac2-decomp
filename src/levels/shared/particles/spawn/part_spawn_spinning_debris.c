/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Moby.pvars of the class that is spawned here. The names are (assumed): its update function was not read. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 min_life;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 max_life;
    /* 0x1C */ s32 effect_slot;
} SpinningDebrisVars;

#define SPINNING_DEBRIS_CLASS 121

extern int part_alloc_effect_slot(Moby *owner, void *position, float ground_weight, float hero_weight,
                                  float attached_weight);
extern void func_002A0F48(Moby *moby);

/* Spawns a piece of debris with a velocity, turned at random on all three axes. It returns the moby, or 0 when there
   is no room. */
Moby *part_l00_spawn_spinning_debris(VecQuad *position, VecQuad *velocity)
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
        min_angle = -3.1415927f;
        max_angle = 3.1415927f;
        vars->unk_14 = 0;
        vars->min_life = 30;
        vars->max_life = 300;
        moby->rot[0] = math_random_float_range(min_angle, max_angle);
        moby->rot[1] = math_random_float_range(min_angle, max_angle);
        moby->rot[2] = math_random_float_range(min_angle, max_angle);
        moby->rot[3] = 0;
        func_002A0F48(moby);
        vars->effect_slot = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
