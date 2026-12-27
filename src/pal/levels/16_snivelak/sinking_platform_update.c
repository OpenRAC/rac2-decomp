#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
#include "game/audio.h"

/* After being triggered, slowly sinks the object for a short time and then stops. */
void sinking_platform_update_l16_pal(Moby *moby) {
    s32 frame;
    s32 frame_low;
    s32 still_running;
    f32 new_height;

    if (moby->state == 0) {
        if (moby->command != 0) {
            moby->state = 1;
            snd_play_from_class_bank(0, 0, moby, 0xE71);
        }
        moby->draw_dist = 0x80;
    }
    if (moby->state == 1) {
        new_height = moby->position[2] - PAL_SPEED(PER_SEC(8));
        frame = moby->state_time + 1;
        frame_low = frame & 0xFFFF;
        moby->state_time = frame;
        still_running = (u32) frame_low < 0x3C;
        moby->position[2] = new_height;
        if (still_running == 0) {
            moby->state = 2;
        }
    }
}
