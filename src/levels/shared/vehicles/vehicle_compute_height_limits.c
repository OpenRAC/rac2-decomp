#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"



typedef struct Mount {
    u8 pad00[0x158];
    f32 f158;
    u8 pad15C[0x1B0 - 0x15C];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x1D0 - 0x1B8];
    f32 f1D0;
    f32 f1D4;
} Mount;

extern f32 coll_find_ground_height(void *, f32, f32, f32, f32);

/* The mount's floor under the entry, raised to its minimum, and the ceiling over the hero. */
/* Works out how low and how high the ridden vehicle may go, from the ground below it and the hero's height. */
void vehicle_compute_height_limits(Moby *entry)
{
    Mount *mount = entry->pvars;
    f32 pos[4] __attribute__((aligned(16)));
    f32 floor_top, hero;
    qcopy(pos, entry->position);
    if (entry->state == 0) {
        mount->f1B0 = coll_find_ground_height(pos, mount->f158 + 20.0f, mount->f158 - 10.0f, mount->f1D4, mount->f1D0);
    } else {
        mount->f1B0 = coll_find_ground_height(pos, entry->position[2] + 2.0f, entry->position[2] - 10.0f, mount->f1D4, mount->f1D0);
    }
    if (mount->f1B0 < mount->f1D4) mount->f1B0 = mount->f1D4;
    floor_top = mount->f1B0 + 1.7f;
    hero = g_hero.motion.pos[2] + 0.1f;
    mount->f1B4 = floor_top > hero ? floor_top : hero;
}
