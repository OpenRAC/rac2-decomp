#include "common.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "game/math.h"

#include "structs/moby.h"

/* One resident word, two states, and a 16-byte table entry: hands the entry to
   math_store_angle_update_result with an alpha of 0x3D7A35E0. */
void mob_store_angle_update_pal(Moby *moby)
{
    s32 link = (s32)moby->pvars;

    if (link == 0)
        return;
    math_store_angle_update_result(moby, link, 0x80AAAAD2, 0x80396464, 0.07330384f);
}
