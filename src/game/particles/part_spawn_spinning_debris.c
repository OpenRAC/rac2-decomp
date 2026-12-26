/* KEPT: the qcopy options and -fno-gcse (config/cflags.txt), for retail's 16-byte copies. */
#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"


/* Moby.pvars of the class that is spawned here. The names are (assumed): its update function was not read. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 turn_speeds[2]; /* radians each frame */
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 life; /* what the timer started with */
    /* 0x1C */ f32 full_scale;
    /* 0x20 */ s32 is_special;
} SpinningDebrisVars;

#define SPINNING_DEBRIS_CLASS 122
#define DEBRIS_SMALL 0 /* half to three quarters of its size */
#define DEBRIS_SPECIAL 2 /* like 1, but is_special is set */


/* Spawns a spinning piece of debris that flies off for a given time. It returns the moby, or 0 when there is no
   room. */
Moby *part_spawn_spinning_debris(void *position, void *velocity, int life, int mode, int flag)
{
    Moby *moby = CreateMoby(SPINNING_DEBRIS_CLASS);
    SpinningDebrisVars *vars;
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
        vec_copy(vars->velocity, velocity);
        slowest = PER_SEC(DEG(360)); /* 6 degrees */
        fastest = PER_SEC(DEG(720)); /* 12 degrees */
        vars->turn_speeds[0] = math_random_float_range(slowest, fastest);
        vars->turn_speeds[1] = math_random_float_range(slowest, fastest);
        vars->timer = life;
        vars->life = life;
        if (mode == DEBRIS_SPECIAL) {
            mode = 1;
            vars->is_special = mode;
        }
        if (mode == DEBRIS_SMALL) {
            moby->scale *= math_random_float_range(0.5f, 0.75f);
        }
        vars->full_scale = moby->scale;
        moby->command = mode | (flag << 1); /* rac1-decomp calls it a command to the moby (assumed) */
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
