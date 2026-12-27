#include "common.h"
#include "structs/moby.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "moby_classes.h"
#include "structs/vector.h"

#define SPINNING_DEBRIS_CLASS 121
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 min_life;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 max_life;
    /* 0x1C */ s32 effect_slot;
} SpinningDebrisVars;

typedef struct {
    char pad00[0x10];
    VecQuad position;
    char state20;
    char pad21[0x30 - 0x21];
    unsigned char alpha;
    char visible;
    short timer;
    char pad34[0x68 - 0x34];
    char *vars;
    char pad6C[0xF0 - 0x6C];
    float spin[3];
    int spin_time;
} MobyView;

/* Spawns object 0x79 at A1 with the state vector A2 (the mini_nuke_projectile_spawn spawner): a random
   spin on all three axes, a 30..300 frame timer and its effect handle. */
Moby *part_spawn_spinning_debris_l00_pal(VecQuad *position, VecQuad *velocity)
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
        vars->min_life = 0x19;
        vars->max_life = 0xFA;
        moby->rot[0] = math_random_float_range(min_angle, max_angle);
        moby->rot[1] = math_random_float_range(min_angle, max_angle);
        moby->rot[2] = math_random_float_range(min_angle, max_angle);
        moby->rot[3] = 0;
        refresh_moby_spatial_bounds(moby);
        vars->effect_slot = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
