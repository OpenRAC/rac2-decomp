/* Draws a beam from the position in D_L00_001AFD78's state object, four quads per segment, and
 * tracks its length: it grows towards the target moby while the hero holds one of its buttonMask
 * buttons and shrinks otherwise.
 *
 * A unit of its own for its flags: the `a.bits = 0` clear needs -frac2-zero-ti-por, the branch
 * onto a divide needs -frac2-hazard-labels, and the small data needs -G8.
 */
#include "include_asm.h"
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword bits;
    float f[4];
} Vec4;

typedef struct {
    unsigned char pad0[0x10];
    Vec4 pos;
    unsigned char pad20[0x11];
    unsigned char f31;
} MobyView;

typedef struct {
    MobyView *target;
    unsigned char pad4[0x1C];
    Vec4 pos;
    Vec4 dir;
    float scroll;
    float length;
} Ctl;

typedef struct {
    Vec4 m[4];
    int col[4];
    float uv[8];
    long long q70;
    long long q78;
    long long q80;
    long long q88;
} Packet;

typedef struct {
    unsigned char pad0[0x80];
    Vec4 v80;
    Vec4 v90;
    unsigned char padA0[0x1E0 - 0xA0];
    short f1E0;
    unsigned char pad1E2[0x340 - 0x1E2];
    int f340;
    unsigned char pad344[0x34E - 0x344];
    short f34E;
    unsigned char pad350[0x1230 - 0x350];
    int f1230;
    unsigned char pad1234[0x2294 - 0x1234];
    int f2294;
    unsigned char pad2298[0x22B4 - 0x2298];
    unsigned char f22B4;
} Hero;

extern Hero g_hero_state;
extern int g_pad_state[];

extern int g_target_lock_disabled __attribute__((sda));
extern float g_tether_beam_length __attribute__((sda));
extern float g_tether_segment_length __attribute__((sda));
extern int g_tether_prim_field_a __attribute__((sda));
extern int g_tether_prim_field_b __attribute__((sda));
extern int g_tether_prim_field_c __attribute__((sda));
extern int g_tether_prim_field_d __attribute__((sda));
extern int g_tether_prim_field_e __attribute__((sda));
extern int g_tether_vertex_color __attribute__((sda));
extern int g_tether_texture __attribute__((sda));
extern float g_tether_scroll_speed __attribute__((sda));
extern float g_tether_grow_speed __attribute__((sda));
extern float g_tether_shrink_speed __attribute__((sda));
extern float g_tether_alpha_a __attribute__((sda));
extern float g_tether_alpha_b __attribute__((sda));
extern float g_tether_pulse_alpha_a __attribute__((sda));
extern float g_tether_pulse_alpha_b __attribute__((sda));
extern float g_tether_uv_offset __attribute__((sda));
extern float g_tether_color_rate_r __attribute__((sda));
extern float g_tether_color_rate_g __attribute__((sda));
extern float g_tether_color_rate_b __attribute__((sda));
extern float g_tether_color_phase_r __attribute__((sda));
extern float g_tether_beam_green_freq __attribute__((sda));
extern float g_tether_beam_blue_freq_b __attribute__((sda));
extern float g_tether_beam_red_freq_b __attribute__((sda));
extern float g_tether_beam_green_freq_b __attribute__((sda));
extern float g_tether_beam_blue_freq_c __attribute__((sda));
extern float g_tether_beam_red_amp __attribute__((sda));
extern float g_tether_beam_green_amp __attribute__((sda));
extern float g_tether_beam_blue_amp __attribute__((sda));
extern float g_tether_beam_phase_scale __attribute__((sda));
extern float g_tether_beam_pulse_speed __attribute__((sda));
extern float g_tether_beam_max_width __attribute__((sda));
extern float g_tether_beam_min_width __attribute__((sda));
extern Ctl *g_target_lock_aim_state __attribute__((sda));
extern int g_frame_l00_counter MACRO_ADDR;

extern long long GetEffectTextureDescriptor(int);
extern float vec_distance_xy(void *, void *);
extern void moby_set_flag_bit(void *, int);
extern void level_capture_checkpoint_state(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_ease_out_quad(float);
extern float math_complement_power(float, int);
extern int FloatToInt(float);
extern float FastAddRotations(float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);

/* Draws the tether beam from the aim state's position as four quads per segment, with pulsing
   width and cycling colors. The beam grows towards the target while the hero holds one of its
   buttons and shrinks otherwise; when it arrives it flags the target. */
void target_tether_draw_beam(MobyView *moby)
{
    Packet quad;
    Vec4 beam_dir;
    Vec4 side_a;
    Vec4 side_b;
    Vec4 along_offset;
    Vec4 width_offset_a;
    Vec4 width_offset_b;
    Vec4 point;
    Ctl *tether;
    long long blend_reg;
    long long blend_reg_swapped;
    int button_held;
    int odd_segment;
    int color;
    int alpha;
    int red;
    int green;
    int blue;
    float target_distance;
    float along;
    float fraction;
    float half_width;
    float pulse;
    float envelope;
    float phase;
    float width_range;
    float uv_far;

    tether = g_target_lock_aim_state;
    if (tether == 0) {
        return;
    }
    quad.q78 = GetEffectTextureDescriptor(g_tether_texture);
    {
        /* Two ALPHA register values: blend_reg_swapped swaps the A and B fields of blend_reg. The order of
           these steps, and building each value in a local of its own, decides sched1's order
           and so local-alloc's priorities for the whole block. */
        long long aShifted = (long long)g_tether_prim_field_a << 2;
        long long bShifted = (long long)g_tether_prim_field_b << 2;
        long long plain, swapped, swappedFull, plainFull;

        uv_far = 1.0f - g_tether_uv_offset;
        swapped = (long long)g_tether_prim_field_b | aShifted;
        plain = (long long)g_tether_prim_field_a | bShifted;
        plainFull = plain | (long long)g_tether_prim_field_c << 4;
        swappedFull = swapped | (long long)g_tether_prim_field_c << 4;
        plainFull |= (long long)g_tether_prim_field_d << 6;
        swappedFull |= (long long)g_tether_prim_field_d << 6;
        plainFull |= (long long)g_tether_prim_field_e << 32;
        blend_reg = plainFull;
        swappedFull |= (long long)g_tether_prim_field_e << 32;
        blend_reg_swapped = swappedFull;
    }
    quad.col[3] = g_tether_vertex_color;
    quad.col[2] = g_tether_vertex_color;
    quad.col[1] = g_tether_vertex_color;
    button_held = (g_pad_state[0x1A0 / 4] & g_hero_state.f1230) != 0;
    quad.col[0] = g_tether_vertex_color;
    quad.q88 = blend_reg;
    quad.uv[0] = g_tether_uv_offset;
    quad.uv[4] = g_tether_uv_offset;
    quad.q80 = 0xFF9000000260LL;
    quad.uv[2] = uv_far;
    quad.uv[6] = uv_far;
    quad.uv[1] = g_tether_uv_offset;
    quad.q70 = 4;
    quad.uv[3] = g_tether_uv_offset;
    quad.uv[5] = uv_far;
    quad.uv[7] = uv_far;

    target_distance = g_tether_beam_length;
    if (g_hero_state.f340 == 0 || g_hero_state.f34E != 0 || g_target_lock_disabled != 0 || g_hero_state.f1E0 != 0) {
        button_held = 0;
    }
    if (tether->target != 0 && tether->target->f31 != 0) {
        target_distance = vec_distance_xy(&moby->pos, &tether->target->pos);
    }
    if (tether->length < target_distance - g_tether_grow_speed * 0.016666668f && button_held != 0) {
        tether->length = tether->length + g_tether_grow_speed * 0.016666668f;
    } else if (tether->length > target_distance + g_tether_shrink_speed * 0.016666668f || button_held == 0) {
        tether->length = tether->length - g_tether_shrink_speed * 0.016666668f;
        if (tether->length < 0.0f) {
            tether->length = 0.0f;
        }
    } else {
        tether->length = target_distance;
    }
    if (button_held != 0 && g_target_lock_disabled == 0 && g_hero_state.f1E0 == 0 && tether->length > target_distance - 0.5f && tether->target != 0) {
        tether->length = 0.0f;
        tether->scroll = 0.0f;
        g_hero_state.f1E0 = 30;
        moby_set_flag_bit(tether->target, 1);
        if (g_hero_state.f22B4 == 0) {
            level_capture_checkpoint_state(&g_hero_state.v80, &g_hero_state.v90);
        }
    }
    if (tether->length > target_distance) {
        tether->length = target_distance;
    }
    tether->scroll = tether->scroll + g_tether_scroll_speed * 0.016666668f;
    if (tether->scroll > g_tether_segment_length + g_tether_segment_length) {
        tether->scroll = tether->scroll - (g_tether_segment_length + g_tether_segment_length);
    }
    side_a.bits = 0;
    side_a.f[0] = 1.0f;
    vec_scale_to_length(&beam_dir, &tether->dir, -1.0f);
    beam_dir.f[2] = -beam_dir.f[2];
    odd_segment = 0;
    FastVecCross(&side_b, &beam_dir, &side_a);
    vec_scale_to_length(&side_b, &side_b, 1.0f);
    FastVecCross(&side_a, &beam_dir, &side_b);
    vec_scale_to_length(&side_a, &side_a, 1.0f);
    width_range = g_tether_beam_max_width - g_tether_beam_min_width;
    for (along = tether->scroll; along < tether->length; along += g_tether_segment_length) {
        if (along <= tether->length) {
            fraction = 0.5f;
            if (g_tether_beam_length < tether->length) {
                if (along < g_tether_beam_length * 0.5f) {
                    fraction = along / g_tether_beam_length;
                } else if (tether->length - g_tether_beam_length * 0.5f < along) {
                    fraction = (along - (tether->length - g_tether_beam_length)) / g_tether_beam_length;
                }
                if (fraction > 1.0f) {
                    fraction = 1.0f;
                } else if (fraction < 0.0f) {
                    fraction = 0.0f;
                }
                phase = along * g_tether_beam_phase_scale;
                pulse = (math_fast_sin_or_cos_b(math_wrap_angle_to_pi(phase + IntToFloat(g_frame_l00_counter) * g_tether_beam_pulse_speed)) + 1.0f) * 0.5f;
                if (pulse > 0.99999f) {
                    pulse = 0.99999f;
                } else if (pulse < 0.01f) {
                    pulse = 0.01f;
                }
                half_width = g_tether_beam_min_width + width_range * math_ease_out_quad(pulse);
            } else {
                fraction = along / tether->length;
                if (fraction > 1.0f) {
                    fraction = 1.0f;
                } else if (fraction < 0.0f) {
                    fraction = 0.0f;
                }
                half_width = g_tether_beam_max_width * math_fast_sin_or_cos_b(fraction * 3.1415927f);
                if (fraction > g_tether_beam_max_width) {
                    fraction = g_tether_beam_max_width;
                } else if (fraction < 0.01f) {
                    fraction = 0.01f;
                }
            }
            envelope = math_complement_power(math_fast_sin_or_cos_b(fraction * 3.1415927f), 2);
            alpha = FloatToInt((odd_segment ? g_tether_alpha_b : g_tether_alpha_a) * envelope);
            red = FloatToInt(g_tether_beam_red_amp * (math_fast_sin_or_cos_b(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_r * IntToFloat(g_frame_l00_counter) + along * g_tether_color_phase_r), g_tether_beam_red_freq_b * 0.017453294f)) + 1.0f));
            green = FloatToInt(g_tether_beam_green_amp * (math_fast_sin_or_cos_b(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_g * IntToFloat(g_frame_l00_counter) + along * g_tether_beam_green_freq), g_tether_beam_green_freq_b * 0.017453294f)) + 1.0f));
            blue = FloatToInt(g_tether_beam_blue_amp * (math_fast_sin_or_cos_b(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_b * IntToFloat(g_frame_l00_counter) + along * g_tether_beam_blue_freq_b), g_tether_beam_blue_freq_c * 0.017453294f)) + 1.0f));
            if ((g_pad_state[0x1A0 / 4] & 8) || g_hero_state.f2294 == 0x1D) {
                alpha = FloatToInt((odd_segment ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a) * math_complement_power(math_fast_sin_or_cos_b(fraction * 3.1415927f), 2));
                if (along < tether->length * 0.5f) {
                    alpha = FloatToInt(odd_segment ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a);
                }
                color = red | (green << 8);
                color = color | (blue << 16);
                color = color | (alpha << 24);
                quad.col[3] = color;
                quad.col[2] = color;
                quad.col[1] = color;
                quad.col[0] = color;
            } else {
                color = red | (green << 8);
                color = color | (blue << 16);
                color = color | (alpha << 24);
                quad.col[3] = color;
                quad.col[2] = color;
                quad.col[1] = color;
                quad.col[0] = color;
            }
            odd_segment ^= 1;

            vec_scale_to_length(&along_offset, &beam_dir, along);
            vec_scale_to_length(&width_offset_a, &side_a, half_width);
            vec_scale_to_length(&width_offset_b, &side_b, half_width);
            FastVecSub(&point, &tether->pos, &along_offset);
            quad.m[3].bits = point.bits;
            FastVecAdd(&point, &quad.m[3], &width_offset_b);
            quad.m[1].bits = point.bits;
            FastVecSub(&point, &quad.m[1], &width_offset_a);
            quad.m[0].bits = point.bits;
            FastVecSub(&point, &quad.m[3], &width_offset_a);
            quad.m[2].bits = point.bits;
            draw_world_quad(&quad, 0, 1);
            FastVecAdd(&point, &quad.m[1], &width_offset_a);
            quad.m[0].bits = point.bits;
            FastVecAdd(&point, &quad.m[3], &width_offset_a);
            quad.m[2].bits = point.bits;
            draw_world_quad(&quad, 0, 1);
            FastVecSub(&point, &quad.m[3], &width_offset_b);
            quad.m[1].bits = point.bits;
            FastVecSub(&point, &quad.m[2], &width_offset_b);
            quad.m[0].bits = point.bits;
            draw_world_quad(&quad, 0, 1);
            FastVecSub(&point, &quad.m[1], &width_offset_a);
            quad.m[0].bits = point.bits;
            FastVecSub(&point, &quad.m[3], &width_offset_a);
            quad.m[2].bits = point.bits;
            draw_world_quad(&quad, 0, 1);
            if (odd_segment) {
                quad.q88 = blend_reg_swapped;
            } else {
                quad.q88 = blend_reg;
            }
        }
    }
}
