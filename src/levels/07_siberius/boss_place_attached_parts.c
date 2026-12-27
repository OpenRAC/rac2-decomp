#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
extern Moby *g_moby_pool_start_l07 __attribute__((sda));
/* Places each of the four attached parts relative to the object. */
void boss_place_attached_parts(Moby *moby)
{
    u8 *vars = moby->pvars;
    u8 *out_b = vars + 0x160;
    u8 *out_a = vars + 0x120;
    s32 *ids = (s32 *)(vars + 0xA8);
    s32 i = 3;

    while (i >= 0) {
        if (*ids != -1) {
            Moby *part = &g_moby_pool_start_l07[*ids];
            moby_get_attachment_rotation_angles(part, moby, part->position, part->rot, out_a, out_b);
        }
        out_b += 0x10;
        out_a += 0x10;
        i--;
        ids++;
    }
}
