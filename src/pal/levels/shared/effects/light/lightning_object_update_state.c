#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"

#include "pvars/flying_enemy3987.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
extern void SpawnSpaceProjectile(float, float, float, void *, int, int, int, float, int, int, int);

/* Kills the object: the type at 0x20 picks the effect, and the hit state at 0x268
   ends up at 0x19. */
void lightning_object_update_state_pal(void *self)
{
    Moby *moby = self;
    FlyingEnemy3987Vars *vars = moby->pvars;
    FlightMotion *motion = moby_get_flight_motion(moby);

    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (vars->delay != 0)
        return;
    if (moby->state == 2) {
        SpawnSpaceProjectile(0.9f, 13.0f, 4.5f, moby, 0x60000080, 0, 1, 1.0f, 0, -1, 0);
    } else if (moby->state == 1) {
        if (math_random_int_below(2) != 0)
            SpawnSpaceProjectile(0.6f, 5.0f, 1.0f, moby, 0x60800000, 1, 0, 1.0f, 0, -1, 0);
        else
            SpawnSpaceProjectile(0.6f, 5.0f, 1.0f, moby, 0x60800080, 1, 0, 1.0f, 0, -1, 0);
    }
    if (math_random_int_below(3) == 0)
        PlayMobySound(0, 0, moby);
    vars->delay = 0x15;
}
