#include "common.h"
#include "structs/moby.h"

/* func_PAL_L15_00437CD0, the PAL copy of func_L15_004320B0: the same C, where scale func_00283CF0(func_002A7878(6.0f, 10.0f)). */
typedef int TI128 __attribute__((mode(TI)));
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern short g_part_channel_timers[] __attribute__((sda));
extern short g_part_channel_reload_values[] __attribute__((sda));

/* Spawns a timed effect moby between two points with a random lifetime and resets the three channel timers. */
char *part_spawn_timed_effect_between_points_pal(char *from_pos, char *to_pos) {
    Moby *moby = CreateMoby(0x11AA);
    int i;

    if (moby != 0) {
        char *vars = moby->pvars;
        int lifetime;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 1;
        *(TI128 *)(vars + 0x10) = *(TI128 *)to_pos;
        *(TI128 *)vars = *(TI128 *)from_pos;
        *(TI128 *)moby->position = *(TI128 *)from_pos;
        lifetime = (((int)(FloatToInt(math_random_float_range(6.0f, 10.0f))) * 5 + 2) / 6);
        *(int *)(vars + 0x50) = lifetime;
        *(int *)(vars + 0x54) = lifetime * 2;
        for (i = 0; i < 3; i++) {
            g_part_channel_timers[i] = -1;
            g_part_channel_reload_values[i] = 10;
        }
    }
    return moby;
}
