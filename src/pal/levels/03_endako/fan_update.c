#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/voice.h"
#include "structs/moby.h"
extern f32  g_fan_rotation_rate __attribute__((sda));
extern f32 g_fan_float_table[] SDATA(g_fan_float_table);

/* Spins a fan at a random speed set when it starts. (PAL) */
void fan_update_l03_pal(Moby *moby)
{
    if (moby->in_view == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->command = (u8)math_random_int_range(5, 10);
        if (math_random_int_below(2) != 0) {
            moby->command += 15;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = FastAddRotations(moby->rot[2],
            g_fan_rotation_rate * PAL_SPEED(DEG_PER_SEC(1)) * (f32)(moby->command - 15));
        break;
    }
}
