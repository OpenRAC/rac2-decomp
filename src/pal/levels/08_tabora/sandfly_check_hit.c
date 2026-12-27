#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"

#include "structs/hero.h"

extern void value_set_and_smooth_pal(Moby *, void *, s32, s32, f32);
extern s32 moby_apply_damage_to_object_pal(Moby *, void *, s32);
extern void vehicle_compute_height_limits(Moby *);
extern void sandfly_release_sounds(Moby *);

/* the driver is primed, the entry follows its mount and then its own update runs */
/* Checks the sandfly for hits: when it is hurt a timer starts or it begins to die, and its sounds are stopped (PAL version). */
void sandfly_check_hit_pal(Moby *moby)
{
    SandflyVars *vars = moby->pvars;
    MobyClass *sub;
    f32 half_size;
    s32 hit_result;

    value_set_and_smooth_pal(moby, (u8 *)vars + 0x1E0, 2, 1, 2.5f);
    vehicle_compute_height_limits(moby);
    sub = moby->pclass;
    half_size = sub->scale * 0.5f;
    moby->scale = half_size;
    hit_result = moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (hit_result != 0) {
        if (vars->info.health <= 0.0f) {
            vars->reaction.flags |= 2;
            vars->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        } else {
            vars->stuck_frames = 275;
        }
        snd_stop_queued(moby);
        sandfly_release_sounds(moby);
    }
}
