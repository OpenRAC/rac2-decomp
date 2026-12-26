#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobySetChildFadeColorsVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 ring_index;
    /* 0x18 */ u8 pad_18[0x10];
    /* 0x28 */ void *child_28;
    /* 0x2C */ void *child_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 green_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 green_48;
    /* 0x4A */ s16 unk_4A;
} MobySetChildFadeColorsVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ScrollingTextureVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
} ScrollingTextureVars;

/* func_PAL_L14_003E96D8, the PAL copy of func_L14_003E5218: the same C, where both ring heights
 * take the 50 Hz scale. */
void moby_set_child_fade_colors_pal(Moby *moby) {
    MobySetChildFadeColorsVars *vars = moby->pvars;
    short ring_index = vars->ring_index;
    if ((short)(ring_index % 2) == 1) {
        int height_a = ((short *)vars)[ring_index];
        int height_b = ((short *)vars)[(ring_index + 1) % 8];
        Moby *child;
        char *child_vars;
        int green;
        child = vars->child_28;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = vars->unk_14 - ((s32)(height_a) * 5 + 2) / 6;
            *(int *)(child_vars + 0x18) = ((s32)(height_a) * 5 + 2) / 6 - ((s32)(height_b) * 5 + 2) / 6;
            green = (vars->green_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->unk_44 << 16) | green | vars->unk_40;
            green = (vars->green_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->unk_4A << 16) | green | vars->unk_46;
            *(float *)(child_vars + 0xC) = 1.0f;
        }
        child = vars->child_2C;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = vars->unk_14 - ((s32)(height_a) * 5 + 2) / 6;
            *(int *)(child_vars + 0x18) = ((s32)(height_a) * 5 + 2) / 6 - ((s32)(height_b) * 5 + 2) / 6;
            green = (vars->green_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->unk_44 << 16) | green | vars->unk_40;
            green = (vars->green_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->unk_4A << 16) | green | vars->unk_46;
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
        vars->unk_10 = 1;
        gfx_set_clamped_view_distance(2048.0f);
        moby->state = 1;
    }
    vars->unk_00 = vars->unk_00 + vars->unk_04 * 1.2f;
    vars->unk_08 = vars->unk_08 + vars->unk_0C * 1.2f;
    if (vars->unk_00 >= 8.0f) {
        vars->unk_00 = vars->unk_00 - 8.0f;
    }
    if (vars->unk_08 >= 8.0f) {
        vars->unk_08 = vars->unk_08 - 8.0f;
    }
    if (flag_is_third_pending_set(moby_copy) != 0) {
        vars->unk_10 = 0;
    }
    if (vars->unk_10 != 0) {
        gfx_add_draw_callback_third(moby_bind_small_data_words, moby_copy);
    }
    vars->unk_04 = math_random_float_range(0.003f, 0.005f);
    vars->unk_0C = math_random_float_range(0.001f, 0.0025f);
}
