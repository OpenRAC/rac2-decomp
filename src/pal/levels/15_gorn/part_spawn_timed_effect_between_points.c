#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/gorn_armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* part_spawn_timed_effect_between_points_pal, the PAL copy of part_spawn_timed_effect_between_points: the same C, where scale FloatToInt(math_random_float_range(6.0f, 10.0f)). */
extern short g_part_channel_timers[] __attribute__((sda));
extern short g_part_channel_reload_values[] __attribute__((sda));

/* Spawns a timed effect moby between two points with a random lifetime and resets the three channel timers. */
char *part_spawn_timed_effect_between_points_pal(char *from_pos, char *to_pos) {
    Moby *moby = CreateMoby(MOBY_CLASS_GORN_ARMED);
    int i;

    if (moby != 0) {
        GornArmedEnemyVars *effect = moby->pvars;
        int frames;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 1;
        vec_copy(effect->end, to_pos);
        vec_copy(effect->start, from_pos);
        vec_copy(moby->position, from_pos);
        frames = PAL_FRAMES(FloatToInt(math_random_float_range(6.0f, 10.0f)));
        effect->lifetime = frames;
        effect->fire_delay = frames * 2;
        for (i = 0; i < 3; i++) {
            g_part_channel_timers[i] = -1;
            g_part_channel_reload_values[i] = 10;
        }
    }
    return moby;
}
