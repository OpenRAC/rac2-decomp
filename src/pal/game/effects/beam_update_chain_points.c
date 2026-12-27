/* beam_update_chain_points_pal, the PAL copy of beam_update_chain_points: the same C, where g_beam_particle_speed_l00 is scaled by 1.2f, the second
 * arguments 15, 15 and 12 of part_spawn_ground_effect become 12, 12 and 10, and beam is declared before i, which puts i << 2 after
 * &beam->end in gcse's buckets and so swaps their spill slots. */
#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/moby.h"
#include "game/particles.h"
typedef struct {
    Vec4 start, end;
    void *target;
    float length;
    int unknown28, timer, light, fade;
    short segment;
} BeamState;
typedef struct { char pad[0x10]; Vec4 pos; } BeamChainPointsObject;
typedef struct { char pad[0x10]; float height; } ThingInfo;

extern int g_current_map_index;
extern int g_current_game_mode_l00;
extern BeamState g_beam_level_params_first_l00[], g_beam_level_params_second_l00[];
extern float g_beam_reach_l00 __attribute__((sda));
extern float g_chain_wave_phase_step __attribute__((sda)), g_chain_amp_start __attribute__((sda)), g_chain_amp_end __attribute__((sda));
extern float g_beam_state_word_a_l00 __attribute__((sda)), g_chain_wave_phase_speed __attribute__((sda)), g_beam_state_word_b_l00 __attribute__((sda));
extern float g_chain_swirl_phase_speed __attribute__((sda)), g_chain_swirl_phase_step __attribute__((sda)), g_chain_wave2_amp __attribute__((sda));
extern float g_chain_radial_scale __attribute__((sda)), g_beam_state_word_c_l00 __attribute__((sda)), g_chain_wave2_phase_speed __attribute__((sda));
extern float g_chain_wave2_phase_step __attribute__((sda)), g_chain_jitter_min __attribute__((sda)), g_chain_jitter_max __attribute__((sda));
extern float g_beam_particle_speed_l00 __attribute__((sda));
extern Vec4 g_beam_ribbon_points_l00[2][20], g_chain_beam_end[], g_beam_ribbon_vecs_l00[];
extern float g_beam_ribbon_ints_a_l00[], g_beam_ribbon_ints_b_l00[];
extern Vec4 g_zero_vector_l00 MACRO_ADDR;

extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Moves the twenty points of the beam chain so they trail from the start toward the locked target. The chain waves about and sheds spark particles (PAL copy). */
void beam_update_chain_points_pal(Moby *actor)
{
    Vec4 goal, dir, side, step, last, delta, tip;
    BeamState *beam = actor->pvars;
    float angle;
    float len;
    float *wave_offset;
    int byte_offset;
    float dist;
    void *target;
    float previous_wave;
    int spin;
    float step_length;
    float weight;
    float wave;
    int i;
    float sway;
    Moby *hero_target;
    float zero;
    Vec4 *last_ptr;
    TargetInfo *info;
    float segments_left;

    if (g_current_map_index == LEVEL_OOZLA && g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
        beam = g_beam_level_params_first_l00;
    if (g_current_map_index == LEVEL_YEEDIL && g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
        beam = g_beam_level_params_second_l00;
    len = g_beam_reach_l00 * 0.05f;
    g_beam_state_word_a_l00 = FastAddRotations(g_beam_state_word_a_l00, g_chain_wave_phase_speed);
    g_beam_state_word_b_l00 = fast_subtract_rotations(g_beam_state_word_b_l00, g_chain_swirl_phase_speed);
    g_beam_state_word_c_l00 = FastAddRotations(g_beam_state_word_c_l00, g_chain_wave2_phase_speed);
    hero_target = 0;
    if (beam->target == 0)
        hero_target = g_hero.lock_moby;
    if ((void *)hero_target != 0) {
        if (beam->target == 0)
            beam->target = hero_target;
    }
    target = beam->target;
    if (target != 0) {
        info = 0;
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE)
            info = moby_get_target_info(target);
        qcopy(&goal, &((BeamChainPointsObject *)beam->target)->pos);
        if ((ThingInfo *)info != 0)
            goal.f[2] += info->aim_height;
        else
            goal.f[2] += 0.2f;
        len = fast_vec_dist(beam, &goal) * 0.05f;
    }
    beam->segment = 0x14;
    FastVecSub(&dir, &beam->end, beam);
    vec_scale_to_length(&dir, &dir, 1.0f);
    if (beam->target != 0) {
        FastVecCross(&side, &dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(&dir, &dir, &side, DEG(10));
    }
    FastVecScale(&last, &dir, len);
    qcopy(g_beam_ribbon_points_l00[0], beam);
    qcopy(g_beam_ribbon_points_l00[1], beam);
    i = 1;
    do {
        float fi = i;
        byte_offset = i * 4;
        weight = IntToFloat(i) * 0.05f;
        wave = g_chain_amp_start + (g_chain_amp_end - g_chain_amp_start) * weight;
        wave = wave * FastSin(math_wrap_angle_to_pi(g_beam_state_word_a_l00 + fi * g_chain_wave_phase_step));
        wave = wave + math_random_signed_float_range(g_chain_jitter_min, g_chain_jitter_max);
        wave_offset = (float *)(byte_offset + (char *)g_beam_ribbon_ints_a_l00);
        previous_wave = *wave_offset;
        *wave_offset = wave;
        g_beam_ribbon_points_l00[0][i].f[2] -= previous_wave;
        FastVecSub(&side, &g_beam_ribbon_points_l00[0][i], &g_beam_ribbon_points_l00[0][i - 1]);
        lerp_vector(&step, &side, &last, 0.85f);
        zero = 0.0f;
        step_length = FastVecLength(&step);
        if (step_length == zero) {
            qcopy(&g_beam_ribbon_points_l00[0][i], &g_beam_ribbon_points_l00[0][i - 1]);
        } else {
            FastVecScale(&step, &step, len / step_length);
            FastVecAdd(&g_beam_ribbon_points_l00[0][i], &g_beam_ribbon_points_l00[0][i - 1], &step);
            qcopy(&last, &step);
        }
        g_beam_ribbon_points_l00[0][i].f[2] += wave;
        FastVecSub(&side, &g_beam_ribbon_points_l00[0][i], &g_beam_ribbon_points_l00[0][i - 1]);
        if (beam->target != 0) {
            FastVecSub(&tip, &goal, &g_beam_ribbon_points_l00[0][i]);
            dist = FastVecLength(&tip);
            if (dist != zero) {
                if (i == 0x13) {
                    sway = 0.5f;
                    len = dist;
                } else if (i >= 0x10) {
                    sway = 0.5f;
                    segments_left = IntToFloat(0x13 - i);
                    len = dist / segments_left;
                } else {
                    sway = 0.1f;
                }
                /* Live across the next call: loop.c hoists this copy, which retail'beam preheader order shows. */
                last_ptr = &last;
                FastVecScale(&tip, &tip, len / dist);
                lerp_vector(last_ptr, last_ptr, &tip, sway);
            }
        }
        angle = math_wrap_angle_to_pi(g_beam_state_word_b_l00 + (float)i * g_chain_swirl_phase_step);
        wave = g_chain_wave2_amp * FastSin(math_wrap_angle_to_pi(g_beam_state_word_c_l00 + (float)i * g_chain_wave2_phase_step));
        qcopy(&g_beam_ribbon_points_l00[1][i], &g_beam_ribbon_points_l00[0][i]);
        wave = wave * FastSin(angle);
        g_beam_ribbon_ints_b_l00[i] = wave;
        g_beam_ribbon_points_l00[1][i].f[2] += wave;
        wave = FastAddRotations(fast_arc_tan(side.f[0], side.f[1]), DEG(90));
        {
            float r2 = g_chain_radial_scale * FastCos(angle);
            delta.f[0] = FastCos(wave) * r2;
            delta.f[1] = FastSin(wave) * r2;
        }
        delta.f[2] = 0.0f;
        qcopy(&g_beam_ribbon_vecs_l00[i], &delta);
        FastVecAdd(&g_beam_ribbon_points_l00[1][i], &g_beam_ribbon_points_l00[1][i], &delta);
        i++;
    } while (i < 0x14);
    qcopy(&beam->end, g_chain_beam_end);
    {
        float pitch = math_random_signed_float_range(DEG(30), DEG(60));
        float yaw = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(&tip, &dir, g_beam_particle_speed_l00 * 1.2f);
        math_apply_axis_rotation_to_quat(&tip, &tip, g_hero.basis[1], yaw);
        math_apply_axis_rotation_to_quat(&tip, &tip, g_hero.basis[2], pitch);
    }
    spin = math_random_int_range(1, 8);
    if (math_random_int_below(2))
        spin = -spin;
    wave = math_random_float_range(0.2f, 0.6f);
    part_spawn_ground_effect(beam, 0xC, wave * 0.3f, wave, beam_get_glow_color() | 0x7F000000, 0, spin, &tip, 0, 0.0f);
    part_spawn_ground_effect(beam, 0xC, wave * 0.15f, wave * 0.5f, 0x307F7F7F, 0, -spin, &tip, 0, 0.0f);
    spin = math_random_int_range(1, 8);
    if (math_random_int_below(2))
        spin = -spin;
    wave = math_random_float_range(0.15f, 3.0f);
    part_spawn_ground_effect(&beam->end, 0xA, wave * 0.1f, wave, beam_get_glow_color() | 0x7F000000, 0, spin, &g_zero_vector_l00, 0, 0.0f);
}
