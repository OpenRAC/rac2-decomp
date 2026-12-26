#include "common.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/screen_adjust_offsets.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GfxVars;

/* gfx_update_screen_fade in its own -g unit: the second fade's division carries the
   statement-boundary padding. */

extern void DrawQuadFaces(void *);
extern void part_draw_lightning_bolts(void *);
extern void part_draw_trail_nodes(void *);
extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern unsigned long g_screen_fade_texture_desc[] __attribute__((sda));

/* Per-frame screen fade of the object: while it is in state 2 (and stays there
   after DrawQuadFaces) the white overlay fades in over 60 frames, otherwise it
   fades out after frame 105 over 15 frames. */
void gfx_update_screen_fade(Moby *object)
{
    GfxVars *vars = object->pvars;
    unsigned char state;
    float t;
    int v;

    g_screen_fade_texture_desc[0] = GetEffectTextureDescriptor(-1);
    state = object->state;
    if (state == 2) {
        DrawQuadFaces(object);
        if (object->state == state) {
            t = IntToFloat(vars->unk_04) / IntToFloat(0x3C);
            v = FloatToInt(math_square(1.0f - t) * 128.0f);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (v << 24) | 0xFFFFFF);
            part_draw_lightning_bolts(object);
            goto done;
        }
    }
    if (vars->unk_04 >= 0x6A) {
        t = IntToFloat(vars->unk_04 - 0x69) / IntToFloat(0xF);
        v = FloatToInt(math_ease_out_quad(t) * 128.0f);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (v << 24) | 0xFFFFFF);
    }
done:
    part_draw_trail_nodes(object);
}
