#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/mutant_firefly.h"

typedef struct Mount {
    u8 pad00[0x1D8];
    f32 f1D8;
    u8 pad1DC[0x224 - 0x1DC];
    f32 f224;
    f32 f228;
    u8 pad22C[0x27C - 0x22C];
    f32 f27C;
    u8 pad280[8];
    f32 f288;
} Mount;

extern f32 coll_get_ground_height_with_limit(void *, f32, f32, f32, f32);

/* The mount's floor under the entry, raised to its minimum, and the ceiling over the hero. */
/* Works out the floor height under the moby and the ceiling height used to keep it above the player. */
void moby_update_floor_and_ceiling_heights(Moby *moby)
{
    MutantFireflyVars *mount = moby->pvars;
    f32 pos[4] __attribute__((aligned(16)));
    f32 top, hero_top;
    qcopy(pos, moby->position);
    if (moby->state == 0) {
        mount->lowest_z = coll_get_ground_height_with_limit(pos, mount->ground_point[2] + 20.0f, mount->ground_point[2] - 10.0f, mount->min_height, mount->ground_offset);
    } else {
        mount->lowest_z = coll_get_ground_height_with_limit(pos, moby->position[2] + 2.0f, moby->position[2] - 10.0f, mount->min_height, mount->ground_offset);
    }
    if (mount->lowest_z < mount->min_height) mount->lowest_z = mount->min_height;
    top = mount->lowest_z + 1.7f;
    hero_top = g_hero.motion.pos[2] + 0.1f;
    mount->target_z = top > hero_top ? top : hero_top;
}
