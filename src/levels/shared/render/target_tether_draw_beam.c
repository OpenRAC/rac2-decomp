#include "names.h"
/* Draws a beam from the position in g_target_lock_aim_state's state object, four quads per segment, and
 * tracks its length: it grows towards the target moby while the hero holds one of its buttonMask
 * buttons and shrinks otherwise.
 *
 * A unit of its own for its flags: the `a.bits = 0` clear needs -frac2-zero-ti-por, the branch
 * onto a divide needs -frac2-hazard-labels, and the small data needs -G8.
 */
#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/world_quad.h"
#include "structs/moby.h"

typedef struct {
    Moby *target;
    unsigned char pad4[0x1C];
    Vec4 pos;
    Vec4 dir;
    float scroll;
    float length;
} TargetTetherBeamControl;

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
extern TargetTetherBeamControl *g_target_lock_aim_state __attribute__((sda));
extern int g_level_frame_count_l00 MACRO_ADDR;

extern float math_complement_power(float, int);

/* Draws the tether beam from the aim state's position as four quads per segment, with pulsing
   width and cycling colors. The beam grows towards the target while the hero holds one of its
   buttons and shrinks otherwise; when it arrives it flags the target. */
void target_tether_draw_beam(Moby *moby)
{
    WorldQuad quad;
    Vec4 beam_dir;
    Vec4 side_a;
    Vec4 side_b;
    Vec4 along_offset;
    Vec4 width_offset_a;
    Vec4 width_offset_b;
    Vec4 point;
    TargetTetherBeamControl *tether;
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
    quad.tex0 = GetEffectTextureDescriptor(g_tether_texture);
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
    quad.colors[3] = g_tether_vertex_color;
    quad.colors[2] = g_tether_vertex_color;
    quad.colors[1] = g_tether_vertex_color;
    button_held = (g_pad_state.held & g_hero.items[0].button_mask) != 0;
    quad.colors[0] = g_tether_vertex_color;
    quad.alpha = blend_reg;
    quad.uv[0][0] = g_tether_uv_offset;
    quad.uv[2][0] = g_tether_uv_offset;
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.uv[1][0] = uv_far;
    quad.uv[3][0] = uv_far;
    quad.uv[0][1] = g_tether_uv_offset;
    quad.clamp = 4;
    quad.uv[1][1] = g_tether_uv_offset;
    quad.uv[2][1] = uv_far;
    quad.uv[3][1] = uv_far;

    target_distance = g_tether_beam_length;
    if (g_hero.grounded_frames == 0 || g_hero.air_frames != 0 || g_target_lock_disabled != 0 || g_hero.move_lock_timer != 0) {
        button_held = 0;
    }
    if (tether->target != 0 && tether->target->in_view != 0) {
        target_distance = vec_distance_xy(moby->position, tether->target->position);
    }
    if (tether->length < target_distance - g_tether_grow_speed * PER_SEC(1) && button_held != 0) {
        tether->length = tether->length + g_tether_grow_speed * PER_SEC(1);
    } else if (tether->length > target_distance + g_tether_shrink_speed * PER_SEC(1) || button_held == 0) {
        tether->length = tether->length - g_tether_shrink_speed * PER_SEC(1);
        if (tether->length < 0.0f) {
            tether->length = 0.0f;
        }
    } else {
        tether->length = target_distance;
    }
    if (button_held != 0 && g_target_lock_disabled == 0 && g_hero.move_lock_timer == 0 && tether->length > target_distance - 0.5f && tether->target != 0) {
        tether->length = 0.0f;
        tether->scroll = 0.0f;
        g_hero.move_lock_timer = 30;
        moby_set_flag_bit(tether->target, 1);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
    }
    if (tether->length > target_distance) {
        tether->length = target_distance;
    }
    tether->scroll = tether->scroll + g_tether_scroll_speed * PER_SEC(1);
    if (tether->scroll > g_tether_segment_length + g_tether_segment_length) {
        tether->scroll = tether->scroll - (g_tether_segment_length + g_tether_segment_length);
    }
    side_a.q = 0;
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
                pulse = (FastSin(math_wrap_angle_to_pi(phase + IntToFloat(g_level_frame_count_l00) * g_tether_beam_pulse_speed)) + 1.0f) * 0.5f;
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
                half_width = g_tether_beam_max_width * FastSin(fraction * PI);
                if (fraction > g_tether_beam_max_width) {
                    fraction = g_tether_beam_max_width;
                } else if (fraction < 0.01f) {
                    fraction = 0.01f;
                }
            }
            envelope = math_complement_power(FastSin(fraction * PI), 2);
            alpha = FloatToInt((odd_segment ? g_tether_alpha_b : g_tether_alpha_a) * envelope);
            red = FloatToInt(g_tether_beam_red_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_r * IntToFloat(g_level_frame_count_l00) + along * g_tether_color_phase_r), g_tether_beam_red_freq_b * DEG(1))) + 1.0f));
            green = FloatToInt(g_tether_beam_green_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_g * IntToFloat(g_level_frame_count_l00) + along * g_tether_beam_green_freq), g_tether_beam_green_freq_b * DEG(1))) + 1.0f));
            blue = FloatToInt(g_tether_beam_blue_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_b * IntToFloat(g_level_frame_count_l00) + along * g_tether_beam_blue_freq_b), g_tether_beam_blue_freq_c * DEG(1))) + 1.0f));
            if ((g_pad_state.held & PAD_R1) || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
                alpha = FloatToInt((odd_segment ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a) * math_complement_power(FastSin(fraction * PI), 2));
                if (along < tether->length * 0.5f) {
                    alpha = FloatToInt(odd_segment ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a);
                }
                color = red | (green << 8);
                color = color | (blue << 16);
                color = color | (alpha << 24);
                quad.colors[3] = color;
                quad.colors[2] = color;
                quad.colors[1] = color;
                quad.colors[0] = color;
            } else {
                color = red | (green << 8);
                color = color | (blue << 16);
                color = color | (alpha << 24);
                quad.colors[3] = color;
                quad.colors[2] = color;
                quad.colors[1] = color;
                quad.colors[0] = color;
            }
            odd_segment ^= 1;

            vec_scale_to_length(&along_offset, &beam_dir, along);
            vec_scale_to_length(&width_offset_a, &side_a, half_width);
            vec_scale_to_length(&width_offset_b, &side_b, half_width);
            FastVecSub(&point, &tether->pos, &along_offset);
            *(VecQuad *)quad.corners[3] = (VecQuad)point.q;
            FastVecAdd(&point, quad.corners[3], &width_offset_b);
            *(VecQuad *)quad.corners[1] = (VecQuad)point.q;
            FastVecSub(&point, quad.corners[1], &width_offset_a);
            *(VecQuad *)quad.corners[0] = (VecQuad)point.q;
            FastVecSub(&point, quad.corners[3], &width_offset_a);
            *(VecQuad *)quad.corners[2] = (VecQuad)point.q;
            draw_world_quad(&quad, 0, 1);
            FastVecAdd(&point, quad.corners[1], &width_offset_a);
            *(VecQuad *)quad.corners[0] = (VecQuad)point.q;
            FastVecAdd(&point, quad.corners[3], &width_offset_a);
            *(VecQuad *)quad.corners[2] = (VecQuad)point.q;
            draw_world_quad(&quad, 0, 1);
            FastVecSub(&point, quad.corners[3], &width_offset_b);
            *(VecQuad *)quad.corners[1] = (VecQuad)point.q;
            FastVecSub(&point, quad.corners[2], &width_offset_b);
            *(VecQuad *)quad.corners[0] = (VecQuad)point.q;
            draw_world_quad(&quad, 0, 1);
            FastVecSub(&point, quad.corners[1], &width_offset_a);
            *(VecQuad *)quad.corners[0] = (VecQuad)point.q;
            FastVecSub(&point, quad.corners[3], &width_offset_a);
            *(VecQuad *)quad.corners[2] = (VecQuad)point.q;
            draw_world_quad(&quad, 0, 1);
            if (odd_segment) {
                quad.alpha = blend_reg_swapped;
            } else {
                quad.alpha = blend_reg;
            }
        }
    }
}
