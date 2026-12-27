#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"

#include "structs/moby.h"
extern void anim_start_blended_pal(void *, int, int, int);
struct LaunchState {
    float direction[4];
    char gap10[8];
    float radius, height;
    char gap20[4];
    unsigned int flags;
    char gap28[4];
    short lifetime;
    char gap2e[14];
    unsigned char active;
    char gap3d;
    short delay;
    float heading;
    int age;
};

/* Sets up a launched object: places it on a circle around its owner, starts its timer and plays the launch animation. */
void moby_init_launched_object_pal(Moby *moby, struct LaunchState *launch, int animation, int flags, int frames, float angle)
{
    TargetInfo *effect;
    int active;
    launch->direction[0] = FastCos(angle) * launch->radius;
    launch->direction[1] = FastSin(angle) * launch->radius;
    launch->direction[2] = launch->height;
    launch->direction[3] = 1.0f;
    {
        float heading = FastAddRotations(angle, DEG(180));
        short lifetime = 250;
        active = 1;
        launch->age = 0;
        launch->delay = 0;
        launch->heading = heading;
        launch->lifetime = lifetime;
        launch->active = active;
    }
    effect = moby_get_target_info(moby);
    if (effect && effect->health == 0.0f) {
        launch->flags |= 0x20;
        moby->collision = 0;
    }
    if (launch->flags & 2)
        anim_start_blended_with_flags(moby, animation, frames, flags, active);
    else
        anim_start_blended_pal(moby, animation, frames, flags);
}
