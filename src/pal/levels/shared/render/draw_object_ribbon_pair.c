#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawObjectRibbonPair2Vars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ s32 unk_38;
} DrawObjectRibbonPair2Vars;

/* draw_object_ribbon_pair_pal, the PAL copy of DrawObjectRibbonPair: the same C, where wrap g_trail_scroll_step (({e}) * 1.2f). */

/* Level 11's own data: the addresses are the ones in level 11, and every other
 * level that holds this function reads its own copy of them. */
extern float g_trail_uv_scroll_l11 __attribute__((sda));
extern float g_trail_scroll_step __attribute__((sda));
extern int g_trail_int_param_a __attribute__((sda));
extern int g_trail_int_param_b __attribute__((sda));
extern float g_trail_width_scale __attribute__((sda));
extern float g_trail_float_param_a __attribute__((sda));
extern float g_trail_float_param_d __attribute__((sda));
extern int g_trail_int_param_c __attribute__((sda));
extern int g_trail_int_param_d __attribute__((sda));
extern float g_trail_float_param_b __attribute__((sda));
extern float g_trail_float_param_c __attribute__((sda));
extern float g_trail_float_param_e __attribute__((sda));

/* The level's table of entries: addressed absolutely, never $gp-relative. */
extern char g_ribbon_row_table[] __attribute__((nosda));

extern void DrawScrollingRibbonWithHaloAlpha(int a0, int a1, int a2, int a3, float f12, float f13, float f14);

/* Clamps the level's timer and hands two table entries to the level's helper:
 * the first at the table's head, the second one record further on. */
void draw_object_ribbon_pair_pal(Moby *moby)
{
    DrawObjectRibbonPair2Vars *vars = moby->pvars;
    float scroll;

    scroll = g_trail_uv_scroll_l11 - ((g_trail_scroll_step) * 1.2f);
    g_trail_uv_scroll_l11 = scroll;
    if (scroll <= -8.0f) {
        g_trail_uv_scroll_l11 = scroll + 8.0f;
    }
    DrawScrollingRibbonWithHaloAlpha(vars->unk_38 * 640 + (int)g_ribbon_row_table,
                      g_trail_int_param_a, g_trail_int_param_b, vars->unk_2C - 2,
                      g_trail_width_scale, g_trail_float_param_a, g_trail_float_param_d);
    DrawScrollingRibbonWithHaloAlpha(vars->unk_38 * 640 + (int)(g_ribbon_row_table + 0x140),
                      g_trail_int_param_c, g_trail_int_param_d, vars->unk_2C,
                      g_trail_float_param_b, g_trail_float_param_c, g_trail_float_param_e);
}
