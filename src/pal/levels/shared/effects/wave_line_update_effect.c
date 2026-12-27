/* UpdateWaveLineEffect_pal, the PAL copy of UpdateWaveLineEffect: the same C. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "pal_units.h"

typedef union {
    Vec4 vector;
    HitInfo packet;
} BoltHit;

/* UpdateWaveLineEffect_pal and wave_line_draw_ribbon read their tuning values through $gp, hence -G8; they
 * are built with -g like the original, whose line notes give the two nops before a division. */

/* A textured quad as draw_world_quad draws it. */

/* What QueueMobyImpact takes: a direction with a range in its last word, then the hit itself. */

typedef struct {
    Vec4 *line;
    Vec4 *wave;
    float phase1;
    float phase2;
    float phase3;
    char pad14[8];
    short timer;
    void *target;
    int color;
    char pad28[8];
    Vec4 pos;
} BoltState;

extern unsigned char g_wave_line_weapon_index[];
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern char wave_line_draw_effect_pal[];
extern float g_wave_ribbon_noise_min __attribute__((sda));
extern float g_wave_ribbon_noise_max __attribute__((sda));
extern float g_wave_ribbon_base_amplitude __attribute__((sda));
extern float g_wave_ribbon_phase1_speed __attribute__((sda));
extern float g_wave_ribbon_phase2_step __attribute__((sda));
extern float g_wave_ribbon_rate_scale __attribute__((sda));
extern float g_wave_ribbon_phase3_step __attribute__((sda));
extern float g_wave_ribbon_phase3_spread __attribute__((sda));
extern float g_wave_ribbon_wave_amplitude __attribute__((sda));
extern float g_wave_ribbon_wave_gain __attribute__((sda));

/* The float arguments sit among the others so that the bank order stays that of the callee. */
extern char *part_spawn_ground_effect(void *position, int size, int color, int mode, float life, float secondLife,
                           int flag, void *vector, float third, int counter);

/* Each frame: sends the hit once the timer runs out, rebuilds the 10-point line and the 19-point
 * wave from their phases, registers the draw callback, and bursts into particles at the end.
 * third and frame stay locals of the burst loop, and size starts at zero there, for the sake of
 * loop.c: frame leaves the loop after third and the colour stays inside it. */
void UpdateWaveLineEffect_pal(Moby *object)
{
    BoltHit scratch;
    BoltState *state = object->pvars;
    float distance = fast_vec_dist(object->position, &state->pos);
    float burst, ratio, spacing, step, speed, azimuth, elevation;
    float point10, amp10, point19, phase19, wave19, amp19, rate19;
    int i, sign, line_idx, wave_idx;

    if (state->timer != 0) {
        if (FastDecTimer(&state->timer) && state->target != 0) {
            scratch.packet.flags = 0x810000;
            scratch.packet.has_push = 1;
            scratch.packet.source = object;
            scratch.packet.damage = (&g_weapon_table_l00[g_wave_line_weapon_index[0]])->damage;
            FastVecSub(&scratch, &state->pos, object->position);
            vec_scale_to_length(&scratch, &scratch, 1);
            scratch.vector.f[3] = HIT_PUSH_MARK;
            scratch.packet.kind = 3;
            scratch.packet.strength = 2;
            scratch.packet.source_class = (u16)object->oclass;
            QueueMobyImpact(state->target, &scratch);
        }
    }

    step = DEG(1);
    point10 = IntToFloat(state->timer);
    point10 = point10 / IntToFloat(5);
    ratio = distance + (0.01f - distance) * point10;
    spacing = ratio / IntToFloat(10);
    state->phase1 = FastAddRotations(state->phase1, g_wave_ribbon_phase1_speed * step);
    state->phase2 = fast_subtract_rotations(state->phase2, g_wave_ribbon_phase2_step);
    state->phase3 = FastAddRotations(state->phase3, g_wave_ribbon_phase3_step);
    step = (360 / IntToFloat(10)) * step;

    for (line_idx = 0; line_idx < 10; line_idx++) {
        point10 = IntToFloat(line_idx);
        IntToFloat(10);
        amp10 = g_wave_ribbon_base_amplitude;
        if (line_idx == 0 || line_idx == 9) {
            amp10 = 0;
        } else {
            amp10 *= FastSin(math_wrap_angle_to_pi(state->phase1 + point10 * step));
            amp10 += math_random_signed_float_range(0, g_wave_ribbon_noise_max);
        }
        state->line[line_idx].f[2] = amp10;
        state->line[line_idx].f[1] = 0.0f;
        state->line[line_idx].f[0] = spacing * point10;
        state->line[line_idx].f[3] = 1;
    }

    for (wave_idx = 0; wave_idx < 19; wave_idx++) {
        point19 = IntToFloat(wave_idx);
        rate19 = point19 * g_wave_ribbon_rate_scale;
        state->wave[wave_idx].f[2] = 0.0f;
        phase19 = math_wrap_angle_to_pi(state->phase2 + rate19);
        wave19 = g_wave_ribbon_wave_amplitude * FastSin(math_wrap_angle_to_pi(state->phase3 + point19 * g_wave_ribbon_phase3_spread));
        amp19 = wave19 * FastSin(phase19) + math_random_signed_float_range(g_wave_ribbon_noise_min, g_wave_ribbon_noise_max);
        state->wave[wave_idx].f[2] += amp19;
        state->wave[wave_idx].f[1] = g_wave_ribbon_wave_gain * FastCos(phase19);
        state->wave[wave_idx].f[0] = spacing * point19;
        state->wave[wave_idx].f[3] = 1;
    }

    gfx_register_overlay_draw_callback(wave_line_draw_effect_pal, object);

    if (state->timer <= 0) {
        for (i = 0; i < 5; i++) {
            float third = 0.0f;
            float frame = PAL_SPEED(PER_SEC(1));
            float size = 0.0f;
            speed = math_random_float_range(1, 6) * frame;
            azimuth = math_random_angle();
            elevation = math_random_angle();
            vec_build_spherical_offset(&scratch, speed, azimuth, elevation);
            sign = math_random_int_range(1, 4);
            if (math_random_int_below(2)) {
                sign = -sign;
            }
            size = math_random_float_range(0.4f, 0.8f);
            part_spawn_ground_effect(&state->pos, 12, state->color | 0x7F000000, 0, size * 0.3f, size, sign, &scratch, third, 0);
            part_spawn_ground_effect(&state->pos, 12, 0x307F7F7F, 0, size * 0.15f, size * 0.5f, -sign, &scratch, third, 0);
        }
        sign = math_random_int_range(1, 8);
        if (math_random_int_below(2)) {
            sign = -sign;
        }
        burst = math_random_float_range(0.15f, 3);
        part_spawn_ground_effect(&state->pos, 10, state->color | 0x7F000000, 0, burst * 0.1f, burst, sign, &g_zero_vector_l00, 0, 0);
    }
}
