#include "common.h"
#include "pvars/rise_fall_moby.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* surface_grid_update_wave_tables_pal, the PAL copy of surface_grid_update_wave_tables: the same C, where scale g_game_time; scale g_game_time; scale g_game_time. */

extern float g_surface_grid_noise_table[];
extern int g_game_time;


/* Fills three columns of the 64-entry, 32-byte-stride table at g_surface_grid_noise_table from the state's
   parameters, one column for each flag bit (0x10, 0x40, 0x20) the state's word at +0x4C has
   clear: a sine of the wrapped phase 8 x 8 grid position, a cosine, and a sine again. */
void surface_grid_update_wave_tables_pal(Moby *object)
{
    RiseFallMobyVars *state = object->pvars;
    int i;

    if (~state->surface_flags & 0x10) {
        for (i = 0; i < 64; i++) {
            int col = i % 8;
            int row = i / 8;

            g_surface_grid_noise_table[i * 8] = FastSin(FloatFraction(state->wave_x * (float)col + state->wave_y * (float)row + (float)(((int)(g_game_time) * 5 + 2) / 6) * state->grid_scale) * 6.2831855f);
        }
    }
    if (~state->surface_flags & 0x40) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 1] = FastCos(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 2] / state->wave_length) * 6.2831855f);
    }
    if (~state->surface_flags & 0x20) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 4] = FastSin(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 3]) * 6.2831855f);
    }
}
