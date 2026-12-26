#include "common.h"
#include "enums/level.h"
#include "pvars/space_enemy_and.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "structs/flight_motion.h"

extern int g_current_map_index;
extern void SpawnSpaceProjectile(char *, int, int, int, float, float, float, float, int, int, int);

/* Spawns the object's effect once its guards clear, then runs the timer and marks the run.
 * The two words of the effect's parameters are the same in both calls, so the compiler
 * loads the constant once and copies it into the two argument registers. */
void moby_spawn_effect_once_pal(Moby *obj)
{
    SpaceEnemyAndVars *s1 = obj->pvars;
    FlightMotion *r;

    r = moby_get_motion_data(obj);
    if (r == 0)
        return;
    if (r->target == 0)
        return;
    if (s1->fire_delay != 0)
        return;
    if (obj->state == 1) {
        if (g_current_map_index == LEVEL_GORN)
            SpawnSpaceProjectile(obj, 0x60008000, 1, 0, 0.6f, 2.0f, 1.0f, 1.0f, 0, -1, 0);
        else
            SpawnSpaceProjectile(obj, 0x60008000, 1, 0, 1.0f, 2.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (math_random_int_below(3) == 0)
        snd_play_from_class_bank(0, 0, obj, 0x957);
    s1->fire_delay = 0x11;
}
