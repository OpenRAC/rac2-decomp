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

extern int text_draw_fixed_jp(u8 *, int, float);
extern u64 GetEffectTextureDescriptor_jp(int);
extern void FontPrintScaled_jp(float, float, u64, u8 *, int, float, u64, u8 *);
extern u8 g_font_glyphs_small_l08[];

void DrawCenteredScaledText_l18_jp(int x, int y, u64 color, u8 *text, int length, float scale) {
    float fx, fy;
    u64 texture;

    fx = x - (text_draw_fixed_jp(text, length, scale) >> 1);
    fy = y;
    texture = GetEffectTextureDescriptor_jp(1);
    FontPrintScaled_jp(fx, fy, color, text, length, scale, texture, g_font_glyphs_small_l08);
}
