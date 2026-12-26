#include "names.h"
/* func_PAL_L00_003D6F08, the PAL copy of func_L00_003D2ED0: the same C, where scale D_L00_001B021C; scale D_L00_001B020C. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RenderRadialRingAndQuadVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x14];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
} RenderRadialRingAndQuadVars;

typedef struct { float x, y, z, w; } EffectVector;
extern short g_lightning_arc_alphas[] MACRO_ADDR;
extern char g_lightning_arc_points[], g_scrolling_ribbon_points[];
extern short g_ribbon_l00_param_a, g_ribbon_l00_param_b;
extern char g_camera_l00_position[];
extern short g_screen_adjust_offsets[];
extern float g_scrolling_ribbon_param_a __attribute__((sda)), g_scrolling_ribbon_param_b __attribute__((sda)), g_scrolling_ribbon_param_c __attribute__((sda)), g_scrolling_ribbon_param_d __attribute__((sda));
extern int g_effect_timer_limit_b __attribute__((sda)), g_effect_timer_limit_a __attribute__((sda));
extern float g_effect_point_length __attribute__((sda)), g_effect_fade_alpha_scale __attribute__((sda));
extern void DrawScrollingRibbonWithFadedEnds(void *, int, int, int, float, float, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecSub(void *, void *,void *);
extern void FastVecAdd(void *, void *,void *);
extern void FastVecCross(void *, void *,void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *,void *);
extern void vec_add_random_offset(void *, float);
extern void gfx_init_quad_packet_state(void *, int, int,int);
extern void draw_world_quad(void *, void *, int);
extern void VU1_addGSregister(int, int);
extern void gfx_draw_colored_rectangle(int, int,int, int, unsigned int);
/* Update four effect strips, then draw the active radial ring and fading quad. */
void RenderRadialRingAndQuad_pal(Moby *object)
{
    char render[0x90];
    EffectVector position, axis, direction;
    struct { EffectVector points[20], offset, center, radial, rotated; int color; } effect;
    int color;
    int i, remaining;
    short *indices = g_lightning_arc_alphas;
    char *records = g_lightning_arc_points;
    RenderRadialRingAndQuadVars *context = object->pvars;
    float fade;
    float radius, spread;
    for (remaining = 3; remaining >= 0; indices++, records += 0x50, remaining--)
        DrawScrollingRibbonWithFadedEnds(records, *indices, *indices, 5, g_scrolling_ribbon_param_a, g_scrolling_ribbon_param_b, 0.2f);
    DrawScrollingRibbonWithFadedEnds(g_scrolling_ribbon_points, g_ribbon_l00_param_a, g_ribbon_l00_param_a, 5, g_scrolling_ribbon_param_c, g_scrolling_ribbon_param_d, 0.2f);
    DrawScrollingRibbonWithFadedEnds(g_scrolling_ribbon_points + 0x50, g_ribbon_l00_param_b, g_ribbon_l00_param_b, 5, g_scrolling_ribbon_param_c, g_scrolling_ribbon_param_d, 0.2f);
    qcopy(&position, context->unk_10);
    gravity_get_up_direction(&position, &axis, 1);
    FastVecSub(&direction, g_camera_l00_position, &position);
    fade = 1.0f;
    vec_scale_to_length(&direction, &direction, fade);
    if (context->unk_44) {
        if (context->unk_44 < (((int)(g_effect_timer_limit_b) * 5 + 2) / 6))
            fade = IntToFloat(context->unk_44) * context->unk_48;
        effect.color = FloatToInt(fade * 64.0f);
        radius = (1.0f - fade) * 10.0f + 0.05f;
        spread = (1.0f - fade) * 0.5f;
        FastVecScale(&effect.offset, g_hero.facing, (1.0f - fade)* 32.0f);
        FastVecAdd(&effect.center, &position, &effect.offset);
        for (i = 0; i < 20; i++) {
            math_build_axis_angle_quat(&effect.rotated, &direction, IntToFloat(i)* 0.3141593f);
            vec_rotate_by_quaternion(&effect.radial, &axis, &effect.rotated);
            FastVecScale(&effect.radial, &effect.radial, radius);
            vec_add_random_offset(&effect.radial, spread);
            FastVecAdd(&effect.points[i], &effect.center, &effect.radial);
        }
        DrawScrollingRibbonWithFadedEnds(effect.points, effect.color, effect.color, 20, 0.3f, 1.2f, 0.2f);
    }
    if (context->unk_28) {
        if (context->unk_28 < (((int)(g_effect_timer_limit_a) * 5 + 2) / 6))
            fade = IntToFloat(context->unk_28) * context->unk_2C;
        else fade = 1.0f;
        gfx_init_quad_packet_state(render, 11, 1, 128);
        color = (FloatToInt(fade * 255.0f) << 24) | 0x808080;
        *(int *)(render+0x4C)=color;
        *(int *)(render+0x48)=color;
        *(int *)(render+0x44)=color;
        *(int *)(render+0x40)=color;
        *(int *)(render+0x50)=0;
        *(int *)(render+0x54)=0;
        *(int *)(render+0x58)=0;
        *(float *)(render+0x5C)=1.0f;
        *(float *)(render+0x60)=1.0f;
        *(int *)(render+0x64)=0;
        *(float *)(render+0x68)=1.0f;
        *(float *)(render+0x6C)=1.0f;
        FastVecScale(&effect.points[0], &direction, -0.1f);
        FastVecAdd(&effect.points[1], g_camera_l00_position, &effect.points[0]);
        FastVecCross(&effect.points[2], &direction, &axis);
        vec_scale_to_length(&effect.points[2], &effect.points[2], g_effect_point_length);
        FastVecCross(&effect.points[3], &effect.points[2], &direction);
        vec_scale_to_length(&effect.points[3], &effect.points[3], g_effect_point_length);
        FastVecAdd(&effect.points[4], &effect.points[1], &effect.points[3]);
        FastVecAdd(render, &effect.points[4], &effect.points[2]);
        FastVecSub(render+0x10, &effect.points[4], &effect.points[2]);
        FastVecSub(&effect.points[4], &effect.points[1], &effect.points[3]);
        FastVecAdd(render+0x20, &effect.points[4], &effect.points[2]);
        FastVecSub(render+0x30, &effect.points[4], &effect.points[2]);
        draw_world_quad(render, 0, 0);
        color = (FloatToInt(g_effect_fade_alpha_scale * fade) << 24) | 0x808080;
        *(int *)(render+0x4C)=color;
        *(int *)(render+0x48)=color;
        *(int *)(render+0x44)=color;
        *(int *)(render+0x40)=color;
        VU1_addGSregister(66, 72);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets[0xA9],0,g_screen_adjust_offsets[0xA8],*(unsigned int *)(render+0x40));
    }
}
