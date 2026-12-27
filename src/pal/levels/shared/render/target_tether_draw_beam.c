#include "names.h"
/* target_tether_draw_beam_pal, the PAL copy of target_tether_draw_beam: the same C. */
/* Draws a beam from the position in g_target_lock_aim_state's state object, four quads per segment, and
 * tracks its length: it grows towards the target moby while the hero holds one of its buttonMask
 * buttons and shrinks otherwise.
 *
 * A unit of its own for its flags: the `a.bits = 0` clear needs -frac2-zero-ti-por, the branch
 * onto a divide needs -frac2-hazard-labels, and the small data needs -G8.
 */
#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/world_quad.h"

typedef struct {
    Moby *moby;
    unsigned char pad4[0x1C];
    Vec4 pos;
    Vec4 dir;
    float f40;
    float f44;
} Ctl;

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
extern int g_level_frame_count_l00 MACRO_ADDR;

extern float math_complement_power(float, int);

void target_tether_draw_beam_pal(Moby *moby)
{
    WorldQuad packet;
    Vec4 b;
    Vec4 a;
    Vec4 c;
    Vec4 vx;
    Vec4 vy;
    Vec4 vz;
    Vec4 p;
    Ctl *control;
    long long alpha0;
    long long alpha1;
    int on;
    int flag;
    int col;
    int alpha;
    int red;
    int green;
    int blue;
    float dist;
    float x;
    float t;
    float w;
    float u;
    float s;
    float phase;
    float range;
    float inv;

    control = g_target_lock_aim_state;
    if (control == 0) {
        return;
    }
    packet.tex0 = GetEffectTextureDescriptor(g_tether_texture);
    {
        /* Two ALPHA register values: alpha1 swaps the A and B fields of alpha0. The order of
           these steps, and building each value in a local of its own, decides sched1's order
           and so local-alloc's priorities for the whole block. */
        long long aShifted = (long long)g_tether_prim_field_a << 2;
        long long bShifted = (long long)g_tether_prim_field_b << 2;
        long long plain, swapped, swappedFull, plainFull;

        inv = 1.0f - g_tether_uv_offset;
        swapped = (long long)g_tether_prim_field_b | aShifted;
        plain = (long long)g_tether_prim_field_a | bShifted;
        plainFull = plain | (long long)g_tether_prim_field_c << 4;
        swappedFull = swapped | (long long)g_tether_prim_field_c << 4;
        plainFull |= (long long)g_tether_prim_field_d << 6;
        swappedFull |= (long long)g_tether_prim_field_d << 6;
        plainFull |= (long long)g_tether_prim_field_e << 32;
        alpha0 = plainFull;
        swappedFull |= (long long)g_tether_prim_field_e << 32;
        alpha1 = swappedFull;
    }
    packet.colors[3] = g_tether_vertex_color;
    packet.colors[2] = g_tether_vertex_color;
    packet.colors[1] = g_tether_vertex_color;
    on = (g_pad_state.held & g_hero.items[0].button_mask) != 0;
    packet.colors[0] = g_tether_vertex_color;
    packet.alpha = alpha0;
    packet.uv[0][0] = g_tether_uv_offset;
    packet.uv[2][0] = g_tether_uv_offset;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.uv[1][0] = inv;
    packet.uv[3][0] = inv;
    packet.uv[0][1] = g_tether_uv_offset;
    packet.clamp = 4;
    packet.uv[1][1] = g_tether_uv_offset;
    packet.uv[2][1] = inv;
    packet.uv[3][1] = inv;

    dist = g_tether_beam_length;
    if (g_hero.grounded_frames == 0 || g_hero.air_frames != 0 || g_target_lock_disabled != 0 || g_hero.move_lock_timer != 0) {
        on = 0;
    }
    if (control->moby != 0 && control->moby->in_view != 0) {
        dist = vec_distance_xy(moby->position, control->moby->position);
    }
    if (control->f44 < dist - g_tether_grow_speed * PAL_SPEED(PER_SEC(1)) && on != 0) {
        control->f44 = control->f44 + g_tether_grow_speed * PAL_SPEED(PER_SEC(1));
    } else if (control->f44 > dist + g_tether_shrink_speed * PAL_SPEED(PER_SEC(1)) || on == 0) {
        control->f44 = control->f44 - g_tether_shrink_speed * PAL_SPEED(PER_SEC(1));
        if (control->f44 < 0.0f) {
            control->f44 = 0.0f;
        }
    } else {
        control->f44 = dist;
    }
    if (on != 0 && g_target_lock_disabled == 0 && g_hero.move_lock_timer == 0 && control->f44 > dist - 0.5f && control->moby != 0) {
        control->f44 = 0.0f;
        control->f40 = 0.0f;
        g_hero.move_lock_timer = 25;
        moby_set_flag_bit(control->moby, 1);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
    }
    if (control->f44 > dist) {
        control->f44 = dist;
    }
    control->f40 = control->f40 + g_tether_scroll_speed * PAL_SPEED(PER_SEC(1));
    if (control->f40 > g_tether_segment_length + g_tether_segment_length) {
        control->f40 = control->f40 - (g_tether_segment_length + g_tether_segment_length);
    }
    a.q = 0;
    a.f[0] = 1.0f;
    vec_scale_to_length(&b, &control->dir, -1.0f);
    b.f[2] = -b.f[2];
    flag = 0;
    FastVecCross(&c, &b, &a);
    vec_scale_to_length(&c, &c, 1.0f);
    FastVecCross(&a, &b, &c);
    vec_scale_to_length(&a, &a, 1.0f);
    range = g_tether_beam_max_width - g_tether_beam_min_width;
    for (x = control->f40; x < control->f44; x += g_tether_segment_length) {
        if (x <= control->f44) {
            t = 0.5f;
            if (g_tether_beam_length < control->f44) {
                if (x < g_tether_beam_length * 0.5f) {
                    t = x / g_tether_beam_length;
                } else if (control->f44 - g_tether_beam_length * 0.5f < x) {
                    t = (x - (control->f44 - g_tether_beam_length)) / g_tether_beam_length;
                }
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }
                phase = x * g_tether_beam_phase_scale;
                u = (FastSin(math_wrap_angle_to_pi(phase + IntToFloat(g_level_frame_count_l00) * g_tether_beam_pulse_speed)) + 1.0f) * 0.5f;
                if (u > 0.99999f) {
                    u = 0.99999f;
                } else if (u < 0.01f) {
                    u = 0.01f;
                }
                w = g_tether_beam_min_width + range * math_ease_out_quad(u);
            } else {
                t = x / control->f44;
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }
                w = g_tether_beam_max_width * FastSin(t * PI);
                if (t > g_tether_beam_max_width) {
                    t = g_tether_beam_max_width;
                } else if (t < 0.01f) {
                    t = 0.01f;
                }
            }
            s = math_complement_power(FastSin(t * PI), 2);
            alpha = FloatToInt((flag ? g_tether_alpha_b : g_tether_alpha_a) * s);
            red = FloatToInt(g_tether_beam_red_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_r * IntToFloat(g_level_frame_count_l00) + x * g_tether_color_phase_r), g_tether_beam_red_freq_b * DEG(1))) + 1.0f));
            green = FloatToInt(g_tether_beam_green_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_g * IntToFloat(g_level_frame_count_l00) + x * g_tether_beam_green_freq), g_tether_beam_green_freq_b * DEG(1))) + 1.0f));
            blue = FloatToInt(g_tether_beam_blue_amp * (FastSin(FastAddRotations(math_wrap_angle_to_pi(g_tether_color_rate_b * IntToFloat(g_level_frame_count_l00) + x * g_tether_beam_blue_freq_b), g_tether_beam_blue_freq_c * DEG(1))) + 1.0f));
            if ((g_pad_state.held & PAD_R1) || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
                alpha = FloatToInt((flag ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a) * math_complement_power(FastSin(t * PI), 2));
                if (x < control->f44 * 0.5f) {
                    alpha = FloatToInt(flag ? g_tether_pulse_alpha_b : g_tether_pulse_alpha_a);
                }
                col = red | (green << 8);
                col = col | (blue << 16);
                col = col | (alpha << 24);
                packet.colors[3] = col;
                packet.colors[2] = col;
                packet.colors[1] = col;
                packet.colors[0] = col;
            } else {
                col = red | (green << 8);
                col = col | (blue << 16);
                col = col | (alpha << 24);
                packet.colors[3] = col;
                packet.colors[2] = col;
                packet.colors[1] = col;
                packet.colors[0] = col;
            }
            flag ^= 1;

            vec_scale_to_length(&vx, &b, x);
            vec_scale_to_length(&vy, &a, w);
            vec_scale_to_length(&vz, &c, w);
            FastVecSub(&p, &control->pos, &vx);
            *(VecQuad *)packet.corners[3] = (VecQuad)p.q;
            FastVecAdd(&p, packet.corners[3], &vz);
            *(VecQuad *)packet.corners[1] = (VecQuad)p.q;
            FastVecSub(&p, packet.corners[1], &vy);
            *(VecQuad *)packet.corners[0] = (VecQuad)p.q;
            FastVecSub(&p, packet.corners[3], &vy);
            *(VecQuad *)packet.corners[2] = (VecQuad)p.q;
            draw_world_quad(&packet, 0, 1);
            FastVecAdd(&p, packet.corners[1], &vy);
            *(VecQuad *)packet.corners[0] = (VecQuad)p.q;
            FastVecAdd(&p, packet.corners[3], &vy);
            *(VecQuad *)packet.corners[2] = (VecQuad)p.q;
            draw_world_quad(&packet, 0, 1);
            FastVecSub(&p, packet.corners[3], &vz);
            *(VecQuad *)packet.corners[1] = (VecQuad)p.q;
            FastVecSub(&p, packet.corners[2], &vz);
            *(VecQuad *)packet.corners[0] = (VecQuad)p.q;
            draw_world_quad(&packet, 0, 1);
            FastVecSub(&p, packet.corners[1], &vy);
            *(VecQuad *)packet.corners[0] = (VecQuad)p.q;
            FastVecSub(&p, packet.corners[3], &vy);
            *(VecQuad *)packet.corners[2] = (VecQuad)p.q;
            draw_world_quad(&packet, 0, 1);
            if (flag) {
                packet.alpha = alpha1;
            } else {
                packet.alpha = alpha0;
            }
        }
    }
}
