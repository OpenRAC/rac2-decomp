#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawTiledScreenOverlayVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
} DrawTiledScreenOverlayVars;

/* The viewport is one array, so its reads stay two-word macros out of delay slots. The phase pointer is set outside the inner loop: loop hoists it, it gets no register, and reload builds the address beside the load. */
extern int g_screen_width[] MACRO_ADDR;
extern int g_tile_int_table[];
extern float IntToFloat(s32);
extern u64 GetEffectTextureDescriptor(s32);
extern int FloatToInt(float);
extern s32 math_random_int_below(s32);
extern void DrawTexturedQuad(int, int, int, int, int, int, int, int, s64, u64);
/* Tiles an alpha-blended texture over the current viewport. */
void DrawTiledScreenOverlay(Moby *actor) {
    DrawTiledScreenOverlayVars *state = actor->pvars;
    u64 texture;
    int color;
    int columns, rows, row, column, nextRow;
    int tex_u, tex_v, x, y;
    float tick, limit, phase, opacity;
    int base;
    float scale[2];
    float pos[2];

    scale[0] = IntToFloat(g_screen_width[2]);
    scale[1] = IntToFloat(g_screen_width[3]);
    texture = GetEffectTextureDescriptor(30);
    rows = g_screen_width[0] / 32 + 1;
    columns = g_screen_width[1] / 32 + 1;
    for (row = 0; row < rows; row++) {
        int *offset_ptr = g_tile_int_table;
        for (column = 0; column < columns; column++) {
            pos[0] = (float)(row << 5);
            pos[1] = (float)(column << 5);
            phase = (float)*offset_ptr;
            tick = IntToFloat(state->unk_140);
            limit = IntToFloat(90);
            opacity = (tick * 127.5f) / limit;
            color = (FloatToInt(opacity) << 24) + 0x00FF7F7F;
            tex_u = math_random_int_below(32);
            tex_v = math_random_int_below(32);
            x = FloatToInt(pos[0] - phase);
            y = FloatToInt(pos[1] - phase);
            DrawTexturedQuad(x, y, 32, 32, tex_u, tex_v, 32, 32, color, texture);
        }
    }
}
