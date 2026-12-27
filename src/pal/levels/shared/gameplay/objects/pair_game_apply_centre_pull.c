#include "common.h"
#include "pal_units.h"

extern float g_pair_game_centre_pull __attribute__((sda));

/* Pulls a velocity towards the centre of the playfield, more strongly the closer the position is to
 * it. */
void pair_game_apply_centre_pull_pal(float x, float y, float unused_step, float *velocity_x, float *velocity_y)
{
    float pull = -(g_pair_game_centre_pull * PAL_ACCEL(PER_SEC_SQ(1))) / (x * x + y * y);

    *velocity_x = *velocity_x + x * pull;
    *velocity_y = *velocity_y + y * pull;
}
