#include "structs/moby.h"

extern Moby *SpawnExplosion(void *position, float size, int shake_camera, int puff_count, int puff_count_2, int puff_count_3, int spark_count, int trail_count, int orient, int has_shockwave, int extra, int flags, void *owner, float distance);

/* Makes a small explosion some way above a moby. */
void part_spawn_small_burst(Moby *moby, float height_offset)
{
    float position[4];

    qcopy(position, moby->position);
    position[2] += height_offset;
    SpawnExplosion(position, 0.5f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0, 20.0f);
}
