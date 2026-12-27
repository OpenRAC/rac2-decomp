#include "common.h"
#include "structs/flight_motion.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/feltzin_enemy_b.h"
#include "structs/moby.h"

extern void SpawnSpaceProjectile(char *object, int a1, int a2, int a3, float f0, float f1, float f2,
                        float f3, int a8, int a9, int a10);

/* Spawns the object's effect after three guards, then runs the follow-up by kind. */
void feltzin_enemy_fire_shot_pal(Moby *object)
{
    FeltzinEnemyBVars *state = object->pvars;
    FlightMotion *effect_rec;

    effect_rec = moby_get_motion_data(object);
    if ((char *)effect_rec == 0)
        return;
    if ((int)effect_rec->target == 0)
        return;
    if (state->delay != 0)
        return;
    SpawnSpaceProjectile(object, 0x60408020, 1, 0, 0.75f, 5.0f, 1.0f, 1.0f, 0, -1, 0);
    if (math_random_int_below(3) != 0)
        snd_play_from_class_bank(0, 0, object, 0xF76);
    state->delay = 0xC;
}
