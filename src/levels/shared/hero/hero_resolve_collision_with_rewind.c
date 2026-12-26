/* hero_resolve_collision_with_rewind in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int func_L00_002B55F0_1(int);


/* Keeps trying to fix the hero collision, stepping the hero back along its recent positions each time, up to 16 tries. */
void hero_resolve_collision_with_rewind(void)
{
    Vec4f *historyTable = ((Vec4f *)g_hero.motion.pos);
    Vec4f *ring = historyTable + 465;
    int i;

    i = 0;
    do {
        if (func_L00_002B55F0_1(i) == 1)
            break;
        if (g_hero.pos_history_count >= 2) {
            g_hero.pos_history_count = g_hero.pos_history_count - 1;
            g_hero.pos_history_index = (g_hero.pos_history_index + 31) % 32;
        }
        *(VecQuad *)historyTable = *(VecQuad *)&ring[g_hero.pos_history_index];
        i++;
    } while (i < 16);
}
