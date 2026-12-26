#include "common.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/screen_adjust_offsets.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxUpdateScreenFadeVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GfxUpdateScreenFadeVars;

extern void DrawQuadFaces_pal(void *);
extern void part_draw_lightning_bolts_pal(void *);
extern void part_draw_trail_nodes(void *);
extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern unsigned long g_screen_fade_texture_desc[] __attribute__((sda));

/* Per-frame screen fade of the object: while it is in state 2 (and stays there
   after DrawQuadFaces_pal) the white overlay fades in over 60 frames, otherwise it
   fades out after frame 105 over 15 frames. */
void gfx_update_screen_fade_pal(Moby *object)
{
    GfxUpdateScreenFadeVars *vars = object->pvars;
    unsigned char state;
    float t;
    int alpha;

    g_screen_fade_texture_desc[0] = GetEffectTextureDescriptor(-1);
    state = object->state;
    if (state == 2) {
        DrawQuadFaces_pal(object);
        if (object->state == state) {
            t = IntToFloat(vars->unk_04) / IntToFloat(0x32);
            alpha = FloatToInt(math_square(1.0f - t) * 128.0f);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (alpha << 24) | 0xFFFFFF);
            part_draw_lightning_bolts_pal(object);
            goto done;
        }
    }
    if (vars->unk_04 >= 0x58) {
        t = IntToFloat(vars->unk_04 - 0x57) / IntToFloat(0xC);
        alpha = FloatToInt(math_ease_out_quad(t) * 128.0f);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (alpha << 24) | 0xFFFFFF);
    }
done:
    part_draw_trail_nodes(object);
}
