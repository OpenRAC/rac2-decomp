#include "common.h"
#include "pal_frames.h"
#include "pvars/keyed_group.h"
#include "pvars/scrolling_texture.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"

/* moby_set_child_fade_colors_pal, the PAL copy of moby_set_child_fade_colors: the same C, where both ring heights
 * take the 50 Hz scale. */
void moby_set_child_fade_colors_pal(Moby *moby) {
    KeyedGroupVars *vars = moby->pvars;
    short index = vars->key_index;
    if ((short)(index % 2) == 1) {
        int height_a = ((short *)vars)[index];
        int height_b = ((short *)vars)[(index + 1) % 8];
        Moby *child;
        KeyedGroupVars *child_vars;
        int green_bits;
        child = vars->child_28;
        if (child) {
            child_vars = child->pvars;
            *(int *)(&child_vars->timer) = *(s16 *)&vars->timer - ((s32)(height_a) * 5 + 2) / 6;
            child_vars->key = PAL_FRAMES(height_a) - PAL_FRAMES(height_b);
            green_bits = (vars->green_bits_42 << 8) | 0x80000000;
            child_vars->linked = child_vars->next_key = (vars->blue_a << 16) | green_bits | vars->red_a;
            green_bits = (vars->green_bits_48 << 8) | 0x80000000;
            child_vars->wrap_count = child_vars->member = (vars->blue_b << 16) | green_bits | vars->red_b;
            *(float *)(&child_vars->pad_00[12]) = 1.0f;
        }
        child = vars->child_2C;
        if (child) {
            child_vars = child->pvars;
            *(int *)(&child_vars->timer) = *(s16 *)&vars->timer - ((s32)(height_a) * 5 + 2) / 6;
            child_vars->key = PAL_FRAMES(height_a) - PAL_FRAMES(height_b);
            green_bits = (vars->green_bits_42 << 8) | 0x80000000;
            child_vars->linked = child_vars->next_key = (vars->blue_a << 16) | green_bits | vars->red_a;
            green_bits = (vars->green_bits_48 << 8) | 0x80000000;
            child_vars->wrap_count = child_vars->member = (vars->blue_b << 16) | green_bits | vars->red_b;
            *(float *)(&child_vars->pad_00[12]) = 1.0f;
        }
    }
}

/* scrolling_texture_update_l14_pal, the PAL copy of scrolling_texture_update_l14: the same C, where both scroll
 * speeds are scaled by 1.2f for 50 Hz. */
void scrolling_texture_update_l14_pal(Moby *moby) {
    Moby *self = moby;
    ScrollingTextureVars *vars = moby->pvars;

    if (moby->state == 0) {
        vars->has_started = 1;
        gfx_set_clamped_view_distance(2048.0f);
        moby->state = 1;
    }
    vars->offset_u = vars->offset_u + vars->step_u * 1.2f;
    vars->offset_v = vars->offset_v + vars->step_v * 1.2f;
    if (vars->offset_u >= 8.0f) {
        vars->offset_u = vars->offset_u - 8.0f;
    }
    if (vars->offset_v >= 8.0f) {
        vars->offset_v = vars->offset_v - 8.0f;
    }
    if (flag_is_third_pending_set(self) != 0) {
        vars->has_started = 0;
    }
    if (vars->has_started != 0) {
        gfx_add_draw_callback_third(moby_draw_fading_quads, self);
    }
    vars->step_u = math_random_float_range(0.003f, 0.005f);
    vars->step_v = math_random_float_range(0.001f, 0.0025f);
}
