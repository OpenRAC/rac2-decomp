#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "globals/particle_effect_slots_data.h"

extern void text_draw_line(int, int y, u64 color, void *text, int character_limit, u64 texture, void *metrics);

extern void gfx_append_draw_list_header(void);

extern void menu_draw_pause_panels(s64);

/* Calls the engine routine at 0x00284EA8 with no arguments. */
void gfx_call_engine_routine(void) {
 gfx_append_draw_list_header();
}

/* Calls an engine routine with zero. */
void gfx_call_engine_routine_zero(void) {
 menu_draw_pause_panels(0);
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern int first_draw_callback_count MACRO_ADDR;

 /* GetEffectTex(int, int) */

/*
 * Four parallel callback lists, each a (function, argument) pair of
 * arrays with its own count, plus a "register" and a "run them all"
 * function per list. The counts are reached with retail's one-register
 * macro form, so they are MACRO_ADDR.
 */
typedef void (*DrawCallback_r002E6CF0)(void *);

extern DrawCallback_r002E6CF0 first_draw_callback_funcs[];

extern void *first_draw_callback_args[];

/* Functions that draw something in this frame, in four lists for four moments of it. */
typedef void (*DrawCallback)(void *);
#define DRAW_CALLBACKS 64 /* in each list */

/* Adds a draw callback and its argument to the first list, if there is room. */
/* rac1-decomp src/game/render/draw.c: AddDrawCallback() */
void gfx_add_draw_callback_first(DrawCallback fn, void *arg) {
    int count = first_draw_callback_count;
    if (count < DRAW_CALLBACKS) {
        first_draw_callback_funcs[count] = fn;
        first_draw_callback_args[count] = arg;
        first_draw_callback_count = count + 1;
    }
}

/* Runs every callback in the first list with its argument. */
typedef void (*Callback_r002E6D40)(void *);
extern volatile int g_world_draw_callback_count_l00 __attribute__((sda));
extern Callback_r002E6D40 g_draw_callbacks_first[];
extern void *g_draw_callback_args_first[];
void gfx_run_draw_callbacks_first(void) {
    int i;
    for (i = 0; i < g_world_draw_callback_count_l00; i++)
        g_draw_callbacks_first[i](g_draw_callback_args_first[i]);
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern int second_draw_callback_count MACRO_ADDR;

 /* GetEffectTex(int, int) */

/*
 * Four parallel callback lists, each a (function, argument) pair of
 * arrays with its own count, plus a "register" and a "run them all"
 * function per list. The counts are reached with retail's one-register
 * macro form, so they are MACRO_ADDR.
 */
typedef void (*DrawCallback_r002E6DB8)(void *);

extern DrawCallback_r002E6DB8 second_draw_callback_funcs[];

extern void *second_draw_callback_args[];

/* Adds a draw callback and its argument to the second list, if there is room. */
/* rac1-decomp src/game/render/draw.c: AddDrawCallback() */
void gfx_add_draw_callback_second(DrawCallback_r002E6DB8 fn, void *arg) {
    int count = second_draw_callback_count;
    if (count < DRAW_CALLBACKS) {
        second_draw_callback_funcs[count] = fn;
        second_draw_callback_args[count] = arg;
        second_draw_callback_count = count + 1;
    }
}

/* Runs every callback in the second list with its argument. */
typedef void (*Callback_r002E6E08)(void *);
extern volatile int g_early_draw_callback_count_l00 __attribute__((sda));
extern Callback_r002E6E08 g_draw_callbacks_second[];
extern void *g_draw_callback_args_second[];
void gfx_run_draw_callbacks_second(void) {
    int i;
    for (i = 0; i < g_early_draw_callback_count_l00; i++)
        g_draw_callbacks_second[i](g_draw_callback_args_second[i]);
}

/* Runs every callback in the fourth list with its argument. */
typedef void (*Callback_r002E6E80)(void *);
extern volatile int g_late_draw_callback_count_l00 __attribute__((sda));
extern Callback_r002E6E80 g_draw_callbacks_fourth[];
extern void *g_draw_callback_args_fourth[];
void gfx_run_draw_callbacks_fourth(void) {
    int i;
    for (i = 0; i < g_late_draw_callback_count_l00; i++)
        g_draw_callbacks_fourth[i](g_draw_callback_args_fourth[i]);
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern int third_draw_callback_count MACRO_ADDR;

 /* GetEffectTex(int, int) */

/*
 * Four parallel callback lists, each a (function, argument) pair of
 * arrays with its own count, plus a "register" and a "run them all"
 * function per list. The counts are reached with retail's one-register
 * macro form, so they are MACRO_ADDR.
 */
typedef void (*DrawCallback_r002E6EF8)(void *);

extern DrawCallback_r002E6EF8 third_draw_callback_funcs[];

extern void *third_draw_callback_args[];

/* Adds a draw callback and its argument to the third list, if there is room. */
/* rac1-decomp src/game/render/draw.c: AddDrawCallback() */
void gfx_add_draw_callback_third(DrawCallback_r002E6EF8 fn, void *arg) {
    int count = third_draw_callback_count;
    if (count < DRAW_CALLBACKS) {
        third_draw_callback_funcs[count] = fn;
        third_draw_callback_args[count] = arg;
        third_draw_callback_count = count + 1;
    }
}

/* Runs every callback in the third list with its argument. */
typedef void (*Callback_r002E6F48)(void *);
extern volatile int g_overlay_draw_callback_count_l00 __attribute__((sda));
extern Callback_r002E6F48 g_draw_callbacks_third[];
extern void *g_draw_callback_args_third[];
void gfx_run_draw_callbacks_third(void) {
    int i;
    for (i = 0; i < g_overlay_draw_callback_count_l00; i++)
        g_draw_callbacks_third[i](g_draw_callback_args_third[i]);
}

extern int measure_text_width(char *text, int length, char *charset);
extern char g_font_glyphs_small_l00[];

/* Measures the width of text using the first character set. */
int text_measure_width_first_set(char *text, int length) {
 return measure_text_width(text, length, g_font_glyphs_small_l00);
}

extern char g_font_glyphs_medium_l00[];

/* Measures the width of text using the second character set. */
int text_measure_width_second_set(char *text, int length) {
 return measure_text_width(text, length, g_font_glyphs_medium_l00);
}

extern char g_font_glyphs_large_l00[];

/* Measures the width of text using the third character set. */
int text_measure_width_third_set(char *text, int length) {
 return measure_text_width(text, length, g_font_glyphs_large_l00);
}

extern int text_measure_width_scaled(void *a0, void *a1, void *a2);
extern char g_font_glyphs_small_l00[];

/* Runs a text helper on two buffers with the first character set. */
int text_measure_width_first_font(void *first, void *second) {
 return text_measure_width_scaled(first, second, g_font_glyphs_small_l00);
}

extern unsigned long GetEffectTextureDescriptor(int);

/* Draws coloured text at a screen position using the third character set. */
void text_draw_coloured(int x, int y, unsigned long colour, char *text, int length) {
 unsigned long texture = GetEffectTextureDescriptor(3);
 text_draw_line(x, y, colour, text, length, texture, g_font_glyphs_large_l00);
}

extern void gfx_init_view_context(void);

/* Refreshes the engine state and the view. */
void gfx_refresh_engine_and_view(void) {
 gfx_append_draw_list_header();
 gfx_init_view_context();
 UpdateViewContext();
}

/* Spawns a burst of sparks around an object, with colours picked by the palette number. */
void part_l00_spawn_spark_burst(Moby *object, void *positionOffset, void *velocityOffset,
                     int count, int palette, float positionSpread, float velocitySpread,
                     float width, float gravity, float duration)
{
    Vec4f position, velocity, endpoint;
    int start, end, i;
    int first, middle, last;
    int texture = 0x1003C;
    float scale, small;
    gravity *= PER_SEC_SQ(1);
    palette &= 0xFF;
    for (i = 0; i < count; i++) {
        vec_random_direction(&position, 0.0f, positionSpread);
        FastVecAdd(&position, &position, positionOffset);
        vec_local_offset_to_world(object, &position, position.x, position.y, position.z);
        vec_random_direction(&velocity, 0.0f, velocitySpread);
        FastVecAdd(&velocity, &velocity, velocityOffset);
        matrix_mul_vec3(&velocity, &velocity, object->rot_rows);
        scale = duration * math_random_float_range(0.5f, 1.5f);
        small = scale * 10.0f;
        first = FloatToInt(small);
        middle = FloatToInt(scale * 40.0f);
        last = FloatToInt(small);
        velocity.w = width * math_random_float_range(0.1f, 0.4f);
        vec_clear_128(&endpoint);
        endpoint.z = -gravity * (float)(first + middle + last);
        FastVecAdd(&endpoint, &endpoint, &velocity);
        switch (palette) {
        case 1:
            start = FastTweenColor(0x80102040, 0x801010A0, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00102040, 0x001010A0, math_random_float_range(0.0f, 1.0f));
            break;
        case 3:
            start = FastTweenColor(0x80201608, 0x80402510, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00201608, 0x00402510, math_random_float_range(0.0f, 1.0f));
            break;
        case 2:
            start = FastTweenColor(0x80104010, 0x8020A020, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00104010, 0x0020A020, math_random_float_range(0.0f, 1.0f));
            break;
        case 0:
        default:
            start = FastTweenColor(0x80004080, 0x80408080, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00004080, 0x00408080, math_random_float_range(0.0f, 1.0f));
            break;
        }
        part_spawn_trail(&position, &velocity, &endpoint, start, end,
                     first, middle, last, texture);
    }
}

/* Does nothing. */
void level_no_op(void)
{
}

extern ParticleEffectSlotsData g_glow_table_l00[];

extern float ref_L00_002ED808_00(float, float);

extern void ref_L00_002ED808_01(void *, int, int);

/* Steps the sixteen slots: eases the angle down by five degrees a tick and drops a slot
   when its countdown reaches zero. DEG(5) is 0x3DB2B8C4 as retail materialises it. */
void part_l00_update_effect_slots(void) {
    ParticleEffectSlotsData *entry = g_glow_table_l00;
    int i = 15;

    do {
        if ((short)entry->frames > 0) {
            entry->angle = ref_L00_002ED808_00(entry->angle, DEG(5));
            if ((short)entry->frames >= 13)
                entry->alpha += 5;
            else
                entry->alpha -= 5;
            entry->frames--;
            if ((short)entry->frames <= 0)
                ref_L00_002ED808_01(entry, 0, 0x20);
        }
        i--;
        entry++;
    } while (i >= 0);
}

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/levels", scale_ticks);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fast_vector_math original assembly. */
ASM_FUNC("asm/levels", scale_by_frame_scale_sq);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/levels", scale_ticks_by_frame_scale_sq);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fast_vector_math original assembly. */
ASM_FUNC("asm/levels", multiply_global_scale);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/levels", scale_game_frame_count);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fast_vector_math original assembly. */
ASM_FUNC("asm/levels", scale_by_frame_time_level);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fast_vector_math original assembly. */
ASM_FUNC("asm/levels", scale_by_frame_time_sq);

/* math_max_float (the two-argument float maximum) is matched in its own
   unit, src/levels/shared/math/math_max_float.c: it needs the -O1 -ffast-math
   profile, which changes the other bodies of this file. */

ASM_FUNC("asm/levels", vector_max);

ASM_FUNC("asm/levels", vector_min);

/* Original assembly: `sd; nop; jr $ra; sw` keeps a nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fast_vector_math original assembly. */
ASM_FUNC("asm/levels", clear_vector_xyz);

ASM_FUNC("asm/levels", vector_length_sq);

ASM_FUNC("asm/levels", is_point_in_sphere);

ASM_FUNC("asm/levels", clamp_vec_length_xy);

ASM_FUNC("asm/levels", pack_vector_s16);

/* Turns `angle` toward `target` by at most `step` without overshooting, and returns the new
   angle. */
float math_clamp_angle_step(float angle, float target, float step)
{
    float difference = fast_subtract_rotations(target, angle);

    if (difference <= 0.0f)
        step = -step;
    if (math_fabs(difference) < step)
        step = math_fabs(difference);
    else if (step < -math_fabs(difference))
        step = -math_fabs(difference);
    return FastAddRotations(angle, step);
}
