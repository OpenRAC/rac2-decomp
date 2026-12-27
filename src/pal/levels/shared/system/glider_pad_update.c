#include "common.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "game/math.h"

#include "structs/moby.h"

/* One resident word, two states, and a 16-byte table entry: hands the entry to
   moby_pulse_glow with an alpha of 0x3D7A35E0. */
/* Updates a Glider Pad: draws its glow effect once it has its data (PAL: different glow angle). */
void glider_pad_update_pal(Moby *moby)
{
    s32 effect_data = (s32)moby->pvars;

    if (effect_data == 0)
        return;
    moby_pulse_glow(moby, effect_data, 0x80AAAAD2, 0x80396464, 0.07330384f);
}
