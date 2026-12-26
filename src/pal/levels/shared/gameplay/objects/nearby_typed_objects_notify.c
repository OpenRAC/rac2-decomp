#include "common.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/placement_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"


extern int D_L00_001B19C8_1[] __attribute__((sda));
extern char *D_L00_001B1EA8_1[] __attribute__((sda));
extern float g_nearby_object_notify_range __attribute__((sda));

extern int pickup_start_fly_if_idle_pal(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void nearby_typed_objects_notify_pal(Moby *arg)
{
    Moby *o;

    if ((D_L00_001B19C8_1[0] & 1) == 0)
        return;

    for (o = D_L00_001B1EA8_1[0]; o != 0; o = o->next) {
        unsigned char state = o->state;

        if (state == MOBY_FREE)
            return;
        if (state == MOBY_DELETED)
            return;
        if (o == 0 || (int)o->pclass == 0 || *(short *)((int)o->pclass + 70) != 0x13)
            continue;
        if (fast_vec_dist(o->position, arg->position) < g_nearby_object_notify_range)
            pickup_start_fly_if_idle_pal(o, arg);
    }
}


