#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/ui.h"
#include "pvars/bomb_glove_shot.h"
#include "pvars/bolt_effect.h"

 /* GetEffectTex(int, int) */

extern int text_draw_fixed_kr(u8 *, int, float);
extern int text_measure_width_small_3_kr(u8 *, int, float);
extern u64 GetEffectTextureDescriptor_kr(int);
extern void FontPrintScaled_kr(float, float, u64, u8 *, int, float, u64, u8 *);
extern u8 g_font_glyphs_small_l08[];

/* Scaled FontPrintCenter: x is moved left by half the scaled text width, then
 * the text is drawn with font texture 1. FontPrintScaled is declared with its
 * integer and float parameters interleaved; each register bank keeps its
 * order, and the interleaving sets the order of the argument moves. */
void DrawCenteredScaledText_kr(int x, int y, u64 color, u8 *text, int length, float scale) {
    float fx, fy;
    u64 texture;

    fx = x - (text_measure_width_small_3_kr(text, length, scale) >> 1);
    fy = y;
    texture = GetEffectTextureDescriptor_kr(1);
    FontPrintScaled_kr(fx, fy, color, text, length, scale, texture, g_font_glyphs_small_l08);
}

void DrawCenteredScaledText_l18_kr(int x, int y, u64 color, u8 *text, int length, float scale) {
    float fx, fy;
    u64 texture;

    fx = x - (text_draw_fixed_kr(text, length, scale) >> 1);
    fy = y;
    texture = GetEffectTextureDescriptor_kr(1);
    FontPrintScaled_kr(fx, fy, color, text, length, scale, texture, g_font_glyphs_small_l08);
}
