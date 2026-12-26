/* func_L00_002B5A88 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */
#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern int func_L00_002B55F0_1(int);

typedef int Quadword __attribute__((mode(TI)));

typedef struct { f32 x, y, z, w; } V4;



/* Keeps trying to fix the hero collision, stepping the hero back along its recent positions each time, up to 16 tries. */
void hero_resolve_collision_with_rewind(void)
{
    V4 *historyTable = ((V4 *)&g_hero.motion);
    V4 *ring = historyTable + 465;
    int i;

    i = 0;
    do {
        if (func_L00_002B55F0_1(i) == 1)
            break;
        if (g_hero.pos_history_count >= 2) {
            g_hero.pos_history_count = g_hero.pos_history_count - 1;
            g_hero.pos_history_index = (g_hero.pos_history_index + 31) % 32;
        }
        *(Quadword *)historyTable = *(Quadword *)&ring[g_hero.pos_history_index];
        i++;
    } while (i < 16);
}
