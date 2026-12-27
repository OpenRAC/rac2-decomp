#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/sandfly.h"
#include "game/collision.h"

/* The mount's floor under the entry, raised to its minimum, and the ceiling over the hero. */
/* Works out how low and how high the ridden vehicle may go, from the ground below it and the hero's height. */
void vehicle_compute_height_limits(Moby *entry)
{
    SandflyVars *mount = entry->pvars;
    f32 pos[4] __attribute__((aligned(16)));
    f32 floor_top, hero;
    qcopy(pos, entry->position);
    if (entry->state == SANDFLY_STARTS) {
        mount->lowest_z = coll_find_ground_height(pos, mount->goal[2] + 20.0f, mount->goal[2] - 10.0f, mount->height, mount->ground_offset);
    } else {
        mount->lowest_z = coll_find_ground_height(pos, entry->position[2] + 2.0f, entry->position[2] - 10.0f, mount->height, mount->ground_offset);
    }
    if (mount->lowest_z < mount->height) mount->lowest_z = mount->height;
    floor_top = mount->lowest_z + 1.7f;
    hero = g_hero.motion.pos[2] + 0.1f;
    mount->ground_z = floor_top > hero ? floor_top : hero;
}
