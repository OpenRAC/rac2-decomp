#include "common.h"
#include "structs/moby.h"


extern u8 g_music_stream_state[];
extern u8 g_hero_state[];
extern void moby_explode(u8 *a0, int a1, int a2);

/* Runs the explosion routine for the object and makes it fully visible. */
void moby_trigger_explosion_pal(Moby *moby) {
    int explode_arg = (int)moby->pvars;
    moby_explode(moby, explode_arg, explode_arg);
    moby->update_dist = 0xFF;
}

