#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void ref_L16_00424B48_00(s32, s32, s8 *, s32);

/* After being triggered, slowly sinks the object for a short time and then stops. */
void sinking_l16_platform_update_pal(Moby *moby) {
    s32 counter;
    s32 counter16;
    s32 under_limit;
    f32 new_z;

    if ((moby->state) == 0) {
        if ((moby->command) != 0) {
            (moby->state) = 1;
            ref_L16_00424B48_00(0, 0, moby, 0xE71);
        }
        (moby->draw_dist) = 0x80;
    }
    if ((moby->state) == 1) {
        new_z = (moby->position[2]) - 0.16000001f;
        counter = (moby->state_time) + 1;
        counter16 = counter & 0xFFFF;
        (moby->state_time) = counter;
        under_limit = (u32) counter16 < 0x3CU;
        (moby->position[2]) = new_z;
        if (under_limit == 0) {
            (moby->state) = 2;
        }
    }
}
