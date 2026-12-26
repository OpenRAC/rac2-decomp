#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/animation.h"

#include "pvars/fuse.h"
#include "structs/moby.h"

extern float moby_update_aim_target_strength_pal(void *, void *);
extern void SetDeathBits_pal(void *, int, int);
extern u8 *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);

/* Counts the object's fuse down. When it runs out the object explodes with a sound and effect and resets. */
void fuse_tick_explode_pal(Moby *moby)
{
    FuseVars *vars = moby->pvars;
    float position[4] __attribute__((aligned(16)));
    float zero = 0.0f;
    float step = moby_update_aim_target_strength_pal(moby, moby_get_hit(moby, 0x10000, 0));
    u16 flags;
    ApproachValue(&vars->info.health, zero, step);
    if (vars->info.health <= zero) {
        SetDeathBits_pal(moby, 0, 3);
        PlayMobySound(1, 0, (char *)moby);
        moby_set_state(moby, 1, -1);
        flags = moby->flags;
        moby->hit_slot = MOBY_NO_HIT;
        flags |= 0x41;
        moby->collision = 0;
        flags &= 0xEFFF;
        moby->flags = flags;
        qcopy(position, moby->position);
        position[2] += 0.5f;
        SpawnExplosion_pal(moby->position, 0, 0, 0, 0, 10, 20, 0, 1.0f, 20.0f, 1, 0, 0, 0);
        anim_start_immediate(moby, 2, 0);
    }
}

