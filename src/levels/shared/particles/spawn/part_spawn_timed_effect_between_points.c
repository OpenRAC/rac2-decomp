#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* The effect's own data. */
typedef struct {
    /* 0x00 */ f32 start[4];
    /* 0x10 */ f32 end[4];
    u8 unk_20[0x30];
    /* 0x50 */ s32 timer; /* in frames (assumed) */
    /* 0x54 */ s32 double_timer;
} TimedEffect;

#define CHANNEL_COUNT 3

extern short g_part_channel_timers[] __attribute__((sda));
extern short g_part_channel_reload_values[] __attribute__((sda));

/* Creates an effect between two points (moby class 4522) that lasts a random time. Returns the moby, or 0. */
Moby *part_spawn_timed_effect_between_points(void *start, void *end)
{
    Moby *moby = CreateMoby(0x11AA /* moby class 4522 */);
    int i;

    if (moby != 0) {
        TimedEffect *effect = moby->pvars;
        int frames;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 1;
        *(VecQuad *)effect->end = *(VecQuad *)end;
        *(VecQuad *)effect->start = *(VecQuad *)start;
        *(VecQuad *)moby->position = *(VecQuad *)start;
        frames = FloatToInt(math_random_float_range(6.0f, 10.0f));
        effect->timer = frames;
        effect->double_timer = frames * 2;
        for (i = 0; i < CHANNEL_COUNT; i++) {
            g_part_channel_timers[i] = -1;
            g_part_channel_reload_values[i] = 10;
        }
    }
    return moby;
}
