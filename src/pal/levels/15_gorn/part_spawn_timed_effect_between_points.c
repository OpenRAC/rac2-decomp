#include "common.h"
#include "pvars/gorn_armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_PAL_L15_00437CD0, the PAL copy of func_L15_004320B0: the same C, where scale func_00283CF0(func_002A7878(6.0f, 10.0f)). */
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern short g_part_channel_timers[] __attribute__((sda));
extern short g_part_channel_reload_values[] __attribute__((sda));

/* Spawns a timed effect moby between two points with a random lifetime and resets the three channel timers. */
char *part_spawn_timed_effect_between_points_pal(char *from_pos, char *to_pos) {
    Moby *moby = CreateMoby(0x11AA);
    int i;

    if (moby != 0) {
        GornArmedEnemyVars *vars = moby->pvars;
        int lifetime;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 1;
        *(VecQuad *)vars->unk_10 = *(VecQuad *)to_pos;
        *(VecQuad *)vars->unk_00 = *(VecQuad *)from_pos;
        *(VecQuad *)moby->position = *(VecQuad *)from_pos;
        lifetime = (((int)(FloatToInt(math_random_float_range(6.0f, 10.0f))) * 5 + 2) / 6);
        vars->lifetime = lifetime;
        vars->unk_54 = lifetime * 2;
        for (i = 0; i < 3; i++) {
            g_part_channel_timers[i] = -1;
            g_part_channel_reload_values[i] = 10;
        }
    }
    return moby;
}
