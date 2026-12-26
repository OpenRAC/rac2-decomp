#include "structs/moby.h"

extern Moby *SpawnExplosion_pal(void *position, int shake_camera, int puff_count, int puff_count_2, int puff_count_3,
                            int spark_count, int trail_count, int orient, float size, float distance,
                            int has_shockwave, int extra, int flags, void *owner);

/* Makes a small explosion some way above a moby. */
void part_spawn_small_burst_pal(Moby *moby, float height_offset)
{
    float position[4];

    qcopy(position, moby->position);
    position[2] += height_offset;
    SpawnExplosion_pal(position, 0, 25, 20, 20, 20, 45, 1, 0.5f, 20.0f, 1, 0, 0, 0);
}
