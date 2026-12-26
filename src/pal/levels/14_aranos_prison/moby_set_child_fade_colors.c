#include "include_asm.h"
#include "common.h"
#include "pvars/keyed_group.h"
#include "pvars/scrolling_texture.h"
#include "structs/moby.h"

/* func_PAL_L14_003E96D8, the PAL copy of func_L14_003E5218: the same C, where both ring heights
 * take the 50 Hz scale. */
void moby_set_child_fade_colors_pal(Moby *moby) {
    KeyedGroupVars *vars = moby->pvars;
    short ring_index = vars->key_index;
    if ((short)(ring_index % 2) == 1) {
        int height_a = ((short *)vars)[ring_index];
        int height_b = ((short *)vars)[(ring_index + 1) % 8];
        Moby *child;
        char *child_vars;
        int green;
        child = (void *)vars->child_28;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = *(s16 *)&vars->timer - ((s32)(height_a) * 5 + 2) / 6;
            *(int *)(child_vars + 0x18) = ((s32)(height_a) * 5 + 2) / 6 - ((s32)(height_b) * 5 + 2) / 6;
            green = (vars->green_bits_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->blue_a << 16) | green | vars->red_a;
            green = (vars->green_bits_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->blue_b << 16) | green | vars->red_b;
            *(float *)(child_vars + 0xC) = 1.0f;
        }
        child = (void *)vars->child_2C;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = *(s16 *)&vars->timer - ((s32)(height_a) * 5 + 2) / 6;
            *(int *)(child_vars + 0x18) = ((s32)(height_a) * 5 + 2) / 6 - ((s32)(height_b) * 5 + 2) / 6;
            green = (vars->green_bits_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->blue_a << 16) | green | vars->red_a;
            green = (vars->green_bits_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->blue_b << 16) | green | vars->red_b;
            *(float *)(child_vars + 0xC) = 1.0f;
        }
    }
}

extern void gfx_set_clamped_view_distance(float);
extern int flag_is_third_pending_set(char *);
extern void gfx_add_draw_callback_third(void (*f)(char *), char *arg);
extern float math_random_float_range(float, float);
extern void moby_bind_small_data_words(char *);

/* func_PAL_L14_003F53E4, the PAL copy of func_L14_003F0D50: the same C, where both scroll
 * speeds are scaled by 1.2f for 50 Hz. */
void scrolling_l14_texture_update_pal(Moby *moby) {
    char *moby_copy = moby;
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
    if (flag_is_third_pending_set(moby_copy) != 0) {
        vars->has_started = 0;
    }
    if (vars->has_started != 0) {
        gfx_add_draw_callback_third(moby_bind_small_data_words, moby_copy);
    }
    vars->step_u = math_random_float_range(0.003f, 0.005f);
    vars->step_v = math_random_float_range(0.001f, 0.0025f);
}
