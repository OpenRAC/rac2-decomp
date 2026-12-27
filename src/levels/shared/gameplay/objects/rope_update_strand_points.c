#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/timed_effect.h"

extern Vec4 g_rope_strand_points[][16];

extern float (*g_paths_l03[])[4];
extern Vec4 g_random_vector_table[];

/* Updates the four rope strands: it copies or builds their points, then adds wobble and sway for drawing. */
void rope_update_strand_points(Moby *object)
{
    Vec4 toward, relative, blended, tangent, radial, jitter;
    TimedEffectVars *state = object->pvars;
    int row, column;
    float segmentLength, vertical, phase, angle, magnitude;

    state->phase_a = FastAddRotations(state->phase_a, state->rate);
    state->phase_b = FastAddRotations(state->phase_b, state->rate);
    state->cycle += state->cycle_rate;
    if (state->cycle > 1.0f)
        state->cycle -= 1.0f;
    for (row = 0; row < 4; row++) {
        if ((state->flags & 1) && state->paths[row] >= 0) {
            Vec4 *source = (Vec4 *)g_paths_l03[state->paths[row]];
            int limit = state->point_count;
            for (column = 0; column < limit; column++)
                qcopy_nc(&g_rope_strand_points[state->first_ribbon + row][column], &source[column + 1]);
            if (state->flags & 8) {
                float distance, strength;
                FastVecSub(&toward, g_hero.motion.pos, state->origin);
                distance = FastVecLength(&toward);
                vec_scale_to_length(&toward, &toward, 1.1f);
                if (!(distance > state->radius + 1.1f)) {
                    strength = 1.0f - (distance - 1.1f) / state->radius;
                    for (column = 0; column < state->point_count; column++) {
                        float length, amount;
                        qcopy(&relative, &g_rope_strand_points[state->first_ribbon + row][column]);
                        FastVecSub(&relative, &relative, state->origin);
                        length = FastVecLength(&relative);
                        if (length > 1.1f)
                            length = 1.1f;
                        length *= 0.9090909f;
                        amount = strength * (1.0f - length);
                        FastVecScale(&blended, &toward, amount);
                        FastVecScale(&relative, &relative, 1.0f - amount);
                        FastVecAdd(&blended, &blended, &relative);
                        FastVecAdd(&g_rope_strand_points[state->first_ribbon + row][column], &blended, state->origin);
                    }
                }
            }
        } else {
            tangent.q = 0;
            tangent.f[3] = 1.0f;
            switch (row) {
            case 0:
                tangent.f[2] += 1.1f;
                break;
            case 1:
                tangent.f[2] -= 0.6395349f;
                tangent.f[1] -= 0.6395349f;
                tangent.f[0] -= 0.6395349f;
                break;
            case 2:
                tangent.f[2] -= 0.6395349f;
                tangent.f[1] -= 0.6395349f;
                tangent.f[0] += 0.6395349f;
                break;
            default:
                tangent.f[2] -= 0.6395349f;
                tangent.f[1] += 0.7857143f;
                break;
            }
            for (column = 0; column < state->point_count; column++) {
                vec_scale_to_length(&radial, &tangent, (float)column / ((float)state->point_count - 0.5f));
                qcopy_nc(&g_rope_strand_points[state->first_ribbon + row][column], &radial);
                FastVecAdd(&g_rope_strand_points[state->first_ribbon + row][column], &g_rope_strand_points[state->first_ribbon + row][column], state->origin);
            }
        }
    }
    FastVecSub(&tangent, &(*(Vec4 *)((unsigned int)g_rope_strand_points + (state->first_ribbon * 256 + 1 * 16))),
                             &(*(Vec4 *)((unsigned int)g_rope_strand_points + (state->first_ribbon * 256 + 0 * 16))));
    segmentLength = FastVecLength(&tangent);
    for (column = 0; column < state->point_count; column++) {
        vertical = 0.0f;
        phase = 0.0f;
        if (!(state->flags & 0x40))
            FastVecScale(&jitter, &g_random_vector_table[column], state->jitter_scale * segmentLength);
        if (!(state->flags & 0x80)) {
            float firstPhase = math_wrap_angle_to_pi(state->phase_a + (float)column * -DEG(102));
            float first = state->amplitude * FastSin(firstPhase);
            phase = math_wrap_angle_to_pi(state->phase_b + (float)column * -DEG(87));
            vertical = segmentLength * (first * FastSin(phase));
        }
        if (!(state->flags & 0x100)) {
            angle = FastAddRotations(fast_arc_tan(tangent.f[0], tangent.f[1]), DEG(90));
            magnitude = segmentLength * state->sway_scale * FastCos(phase);
            radial.f[0] = FastCos(angle) * magnitude;
            radial.f[1] = FastSin(angle) * magnitude;
            radial.f[2] = 0.0f;
        }
        for (row = 0; row < 4; row++) {
            qcopy_nc(&g_rope_strand_points[state->first_ribbon + row + 4][column], &g_rope_strand_points[state->first_ribbon + row][column]);
            if (column != 0 && column != state->point_count - 1) {
                if (!(state->flags & 0x40)) {
                    FastVecAdd(&g_rope_strand_points[state->first_ribbon + row + 4][column], &g_rope_strand_points[state->first_ribbon + row + 4][column], &jitter);
                    FastVecAdd(&g_rope_strand_points[state->first_ribbon + row][column], &g_rope_strand_points[state->first_ribbon + row][column], &jitter);
                }
                if (!(state->flags & 0x80))
                    g_rope_strand_points[state->first_ribbon + row + 4][column].f[2] += vertical;
                if (!(state->flags & 0x100))
                    FastVecAdd(&g_rope_strand_points[state->first_ribbon + row + 4][column], &g_rope_strand_points[state->first_ribbon + row + 4][column], &radial);
            }
        }
    }
}
