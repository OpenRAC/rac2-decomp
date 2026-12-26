#include "common.h"
#include "pvars/banner.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AtHeightVars {
    /* 0x00 */ u8 pad_00[0x158];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
} AtHeightVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PartEmit2Vars {
    /* 0x00 */ u8 pad_00[0x158];
    /* 0x158 */ f32 unk_158;
} PartEmit2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct RibbonVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x80];
    /* 0xA0 */ f32 control[4];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ u8 pad_C0[0x98];
    /* 0x158 */ f32 unk_158;
} RibbonVars;

/* Small-data controls this level reads through $gp in ordinary flow. */
extern s32 g_enemy_timer_threshold __attribute__((sda));

extern s32 g_enemy_timer_min __attribute__((sda));

extern s32 g_enemy_timer_max __attribute__((sda));

extern f32 g_enemy_smooth_time __attribute__((sda));

extern f32 g_shot_hit_height __attribute__((sda));

extern f32 g_probe_threshold __attribute__((sda));

extern f32 g_probe_height_range __attribute__((sda));

extern f32 g_probe_height_min __attribute__((sda));

extern f32 g_probe_height_base __attribute__((sda));

extern s32 math_random_int_range(s32, s32);

extern int FastDecTimer(void *);

extern int fast_dec_word_timer(s32);

extern void value_set_and_smooth(void *, void *, s32, s32, f32);


extern s32 func_00337AD8(s32, s32, f32);

extern void gfx_l00_draw_billboard_quad(void *, s32, f32, f32);

/* Renews the state's 0x39A banner: resamples the 0x390 countdown, refreshes the two
   clearings and bumps the object's own 0x96 counter before the shared follow-up. */
/* Asks the shared vertex probe for the object's 0x78 mask and places the resulting
   height with the state's own 0x158 rise. */
void probe_place_at_height(Moby *obj) {
    AtHeightVars *state = obj->pvars;
    if (g_probe_threshold < state->unk_15C) {
        s32 probe = func_00337AD8(obj->glow_color & 0xFFFFFF, obj->glow_color,
                                  state->unk_15C);
        gfx_l00_draw_billboard_quad(obj->position, probe,
                          g_probe_height_min + g_probe_height_range * state->unk_158,
                          g_probe_height_base);
    }
}

/* hands the two sampled buffers and the measured flag pair to the shared placement. */
extern s32 coll_cast_object_line(void *, void *, void *, s32, f32, f32, s32, s32, s32);

/* The state's banner timer: the shared helper refits the object's height against the
   state's own rise, and the two ends of the countdown are eased into the frame rate. */
extern f32 g_fade_burst_intensity_start __attribute__((sda));

extern f32 g_fade_burst_intensity_end[] __attribute__((sda));

extern s32 g_fade_burst_particle_scale __attribute__((sda));

extern f32 g_fade_burst_flare_size __attribute__((sda));

extern void gfx_set_gs_register_constant(void);

extern f32 math_lerp_float(f32, f32, f32);

extern s32 FloatToInt(f32);

extern void gfx_draw_lens_flare_quad(void *, void *, s32, s32, f32, f32, f32);

/* Emits a burst of effect particles whose number and size depend on the fade level at +0x158. */
void part_emit_fade_burst(Moby *obj) {
    PartEmit2Vars *state;
    f32 intensity;
    s32 particleCount;

    gfx_set_gs_register_constant();
    state = obj->pvars;
    intensity = math_lerp_float(g_fade_burst_intensity_start, g_fade_burst_intensity_end[0], state->unk_158);
    if (state->unk_158 < 0.1f) {
        particleCount = FloatToInt((f32)g_fade_burst_particle_scale * state->unk_158 * 10.0f);
    } else {
        particleCount = FloatToInt((f32)g_fade_burst_particle_scale * (1.0f - state->unk_158));
    }
    gfx_draw_lens_flare_quad(obj->position, obj->rot_rows, particleCount, 0, intensity, g_fade_burst_flare_size, 0.08f);
}

extern int g_ribbon_l18_point_count __attribute__((sda));
extern float g_ribbon_step __attribute__((sda));
extern float g_ribbon_first_width_min __attribute__((sda));
extern float g_ribbon_first_width_max __attribute__((sda));
extern float g_ribbon_second_width_min __attribute__((sda));
extern float g_ribbon_second_width_max __attribute__((sda));
extern int g_ribbon_l18_color_a __attribute__((sda));
extern int g_ribbon_l18_color_b __attribute__((sda));
extern float g_ribbon_small_flare_size __attribute__((sda));
extern int g_ribbon_large_sprite_id __attribute__((sda));
extern int g_ribbon_small_sprite_id __attribute__((sda));
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern void part_build_jittered_curve(void *, int, void *, float);
extern void ribbon_draw_along_points(void *, int, int, int, int, float, float);
extern void part_draw_billboard_sprite(void *, int, float, int, float, int, int);

/* Builds and draws the state's two ribbons (control points at +0 and +0xA0, faded by the
   0x158 level), then emits the paired particle bursts at +0, +0x10, +0xA0 and +0xB0. The
   point buffer is sized by the level's count control. */
void ribbon_draw_with_bursts(Moby *object)
{
    RibbonVars *state = object->pvars;
    int count = g_ribbon_l18_point_count;
    typedef struct { float values[4]; } Point __attribute__((aligned(16)));
    Point points[count];
    float step = g_ribbon_step;
    int life;
    float first, second, large, small;

    life = math_random_int_range(48, 128);
    first = (1.0f - state->unk_158) * math_random_float_range(g_ribbon_first_width_min, g_ribbon_first_width_max);
    second = (1.0f - state->unk_158) * math_random_float_range(g_ribbon_second_width_min, g_ribbon_second_width_max);
    part_build_jittered_curve(points, count, state, step);
    ribbon_draw_along_points(points, count, life, g_ribbon_l18_color_a, g_ribbon_l18_color_b, first, second);
    life = math_random_int_range(48, 128);
    first = (1.0f - state->unk_158) * math_random_float_range(g_ribbon_first_width_min, g_ribbon_first_width_max);
    second = (1.0f - state->unk_158) * math_random_float_range(g_ribbon_second_width_min, g_ribbon_second_width_max);
    part_build_jittered_curve(points, count, state->control, step);
    ribbon_draw_along_points(points, count, life, g_ribbon_l18_color_a, g_ribbon_l18_color_b, first, second);
    small = g_ribbon_small_flare_size * (1.0f - state->unk_158);
    large = small * 0.5f;
    part_draw_billboard_sprite(state, g_ribbon_large_sprite_id, large, math_random_int_range(80, 96), math_random_angle(), 49, 2);
    small *= 0.7f;
    part_draw_billboard_sprite(state, g_ribbon_small_sprite_id, small, math_random_int_range(8, 22), math_random_angle(), 11, 2);
    part_draw_billboard_sprite(state->unk_10, g_ribbon_large_sprite_id, large, math_random_int_range(80, 96), math_random_angle(), 49, 2);
    part_draw_billboard_sprite(state->unk_10, g_ribbon_small_sprite_id, small, math_random_int_range(8, 22), math_random_angle(), 11, 2);
    part_draw_billboard_sprite(state->control, g_ribbon_large_sprite_id, large, math_random_int_range(80, 96), math_random_angle(), 49, 2);
    part_draw_billboard_sprite(state->control, g_ribbon_small_sprite_id, small, math_random_int_range(8, 22), math_random_angle(), 11, 2);
    part_draw_billboard_sprite(state->unk_B0, g_ribbon_large_sprite_id, large, math_random_int_range(80, 96), math_random_angle(), 49, 2);
    part_draw_billboard_sprite(state->unk_B0, g_ribbon_small_sprite_id, small, math_random_int_range(8, 22), math_random_angle(), 11, 2);
}


/* Copies one 16-byte quadword from src to dst with a single 128-bit load and store. */

extern void vec_random_direction(void *, f32, f32);
extern int math_random_int_below(int);
extern void matrix_mul_vec3(void *, const void *, const void *);
extern void FastVecAdd(void *, void *, void *);
extern unsigned char g_emitter_offset_vectors[];
extern f32 g_ribbon_emitter_angle_a_deg __attribute__((sda));
extern f32 g_ribbon_emitter_angle_b_deg __attribute__((sda));
extern f32 g_ribbon_emitter_spread_a __attribute__((sda));
extern f32 g_ribbon_emitter_spread_b __attribute__((sda));

/* Sets up the two ribbon emitters with random settings and a random starting point near the object. */
void ribbon_init_emitters(Moby *obj)
{
    BannerVars *state = obj->pvars;
    f32 point[4] __attribute__((aligned(16)));
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *emitter = (u8 *)state + i * 0xA0;

        vec_random_direction(emitter + 0x60, g_ribbon_emitter_angle_a_deg * 0.00029088824f, g_ribbon_emitter_angle_b_deg * 0.00029088824f);
        vec_random_direction(emitter + 0x70, g_ribbon_emitter_angle_a_deg * 0.00029088824f, g_ribbon_emitter_angle_b_deg * 0.00029088824f);
        vec_random_direction(emitter + 0x80, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        vec_random_direction(emitter + 0x90, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        qcopy(state, state->position);
        qcopy(state->unk_0A0, state->position);
        matrix_mul_vec3(point, g_emitter_offset_vectors + math_random_int_below(6) * 16, obj->rot_rows);
        FastVecAdd(point, obj->position, point);
        qcopy(state->points, point);
    }
}
