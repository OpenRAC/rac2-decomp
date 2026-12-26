#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SurfaceGrid4Vars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0xC];
    /* 0x4C */ s32 unk_4C;
} SurfaceGrid4Vars;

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
    SurfaceGrid4Vars *state = object->pvars;
    int i;

    if (~state->unk_4C & 0x10) {
        for (i = 0; i < 64; i++) {
            int col = i % 8;
            int row = i / 8;

            g_surface_grid_noise_table[i * 8] = FastSin(FloatFraction(state->unk_38 * (float)col + state->unk_3C * (float)row + (float)(((int)(g_game_time) * 5 + 2) / 6) * state->unk_30) * 6.2831855f);
        }
    }
    if (~state->unk_4C & 0x40) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 1] = FastCos(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 2] / state->unk_24) * 6.2831855f);
    }
    if (~state->unk_4C & 0x20) {
        for (i = 0; i < 64; i++)
            g_surface_grid_noise_table[i * 8 + 4] = FastSin(FloatFraction((float)(((int)(g_game_time) * 5 + 2) / 6) * g_surface_grid_noise_table[i * 8 + 3]) * 6.2831855f);
    }
}
