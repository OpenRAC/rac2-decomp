#include "common.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"


extern int g_level_frame_count_l00[] __attribute__((sda));
extern char *g_moby_list_head_l00[] __attribute__((sda));
extern float g_nearby_object_notify_range __attribute__((sda));

extern int pickup_start_fly_if_idle_pal(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void nearby_typed_objects_notify_pal(Moby *arg)
{
    Moby *o;

    if ((g_level_frame_count_l00[0] & 1) == 0)
        return;

    for (o = g_moby_list_head_l00[0]; o != 0; o = o->next) {
        unsigned char state = o->state;

        if (state == MOBY_FREE)
            return;
        if (state == MOBY_DELETED)
            return;
        if (o == 0 || o->pclass == 0 || o->pclass->type != 0x13)
            continue;
        if (fast_vec_dist(o->position, arg->position) < g_nearby_object_notify_range)
            pickup_start_fly_if_idle_pal(o, arg);
    }
}


