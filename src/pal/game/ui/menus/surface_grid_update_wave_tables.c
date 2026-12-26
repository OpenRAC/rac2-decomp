#include "common.h"
#include "structs/moby.h"

/* func_PAL_00304D90, the PAL copy of func_00303BF8: the same C, where scale D_001B1688; scale D_001B1688; scale D_001B1688. */

extern float g_surface_grid_noise_table[];
extern int g_game_time;

extern float FloatFraction(float);
extern float FastSin(float);
extern float FastCos(float);

/* Fills three columns of the 64-entry, 32-byte-stride table at D_002222E0 from the state's
   parameters, one column for each flag bit (0x10, 0x40, 0x20) the state's word at +0x4C has
   clear: a sine of the wrapped phase 8 x 8 grid position, a cosine, and a sine again. */
void surface_grid_update_wave_tables_pal(Moby *object)
{
    char *state = object->pvars;
    int i;

    if (~*(int *)(state + 0x4C) & 0x10) {
        for (i = 0; i < 64; i++) {
            int col = i % 8;
            int row = i / 8;

            g_surface_grid_noise_table[i * 8] = FastSin(FloatFraction(*(float *)(state + 0x38) * (float)col + *(float *)(state + 0x3C) * (float)row + (float)(((int)(g_game_time) * 5 + 2) / 6) * *(float *)(state + 0x30)) * 6.2831855f);
        }
    }
    if (~*(int *)(state + 0x4C) & 0x40) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 1] = FastCos(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 2] / *(float *)(state + 0x24)) * 6.2831855f);
    }
    if (~*(int *)(state + 0x4C) & 0x20) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 4] = FastSin(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 3]) * 6.2831855f);
    }
}
