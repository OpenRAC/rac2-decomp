#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/timed_effect.h"

extern Vec4 g_rope_strand_points[][16];

typedef struct {
    unsigned char pad_0[0x28];
    int groups[4];
    int count;
    int flags;
    unsigned char pad_40[0x44];
    float cycle;
    float cycleRate;
    unsigned char pad_8C[0x4];
    float jitterScale;
    float phaseA;
    float rate;
    unsigned char pad_9C[0x4];
    float amplitude;
    float swayScale;
    float phaseB;
    unsigned char pad_AC[0x28];
    float radius;
    unsigned char pad_D8[0x4];
    int pool;
    float center[4];
} RopeState;

extern float (*g_path_l03_entry_table[])[4];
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
        if ((state->flags & 1) && state->groups[row] >= 0) {
            Vec4 *source = (Vec4 *)g_path_l03_entry_table[state->groups[row]];
            int limit = state->count;
            for (column = 0; column < limit; column++)
                qcopy_nc(&g_rope_strand_points[state->burst_count + row][column], &source[column + 1]);
            if (state->flags & 8) {
                float distance, strength;
                FastVecSub(&toward, (g_hero.motion.pos), state->origin);
                distance = FastVecLength(&toward);
                vec_scale_to_length(&toward, &toward, 1.1f);
                if (!(distance > state->radius + 1.1f)) {
                    strength = 1.0f - (distance - 1.1f) / state->radius;
                    for (column = 0; column < state->count; column++) {
                        float length, amount;
                        qcopy(&relative, &g_rope_strand_points[state->burst_count + row][column]);
                        FastVecSub(&relative, &relative, state->origin);
                        length = FastVecLength(&relative);
                        if (length > 1.1f)
                            length = 1.1f;
                        length *= 0.9090909f;
                        amount = strength * (1.0f - length);
                        FastVecScale(&blended, &toward, amount);
                        FastVecScale(&relative, &relative, 1.0f - amount);
                        FastVecAdd(&blended, &blended, &relative);
                        FastVecAdd(&g_rope_strand_points[state->burst_count + row][column], &blended, state->origin);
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
                tangent.f[2] -= 0.6395348906517029f;
                tangent.f[1] -= 0.6395348906517029f;
                tangent.f[0] -= 0.6395348906517029f;
                break;
            case 2:
                tangent.f[2] -= 0.6395348906517029f;
                tangent.f[1] -= 0.6395348906517029f;
                tangent.f[0] += 0.6395348906517029f;
                break;
            default:
                tangent.f[2] -= 0.6395348906517029f;
                tangent.f[1] += 0.785714328289032f;
                break;
            }
            for (column = 0; column < state->count; column++) {
                vec_scale_to_length(&radial, &tangent, (float)column / ((float)state->count - 0.5f));
                qcopy_nc(&g_rope_strand_points[state->burst_count + row][column], &radial);
                FastVecAdd(&g_rope_strand_points[state->burst_count + row][column], &g_rope_strand_points[state->burst_count + row][column], state->origin);
            }
        }
    }
    FastVecSub(&tangent, &(*(Vec4 *)((unsigned int)g_rope_strand_points + ((state->burst_count) * 256 + (1) * 16))),
                             &(*(Vec4 *)((unsigned int)g_rope_strand_points + ((state->burst_count) * 256 + (0) * 16))));
    segmentLength = FastVecLength(&tangent);
    for (column = 0; column < state->count; column++) {
        vertical = 0.0f;
        phase = 0.0f;
        if (!(state->flags & 0x40))
            FastVecScale(&jitter, &g_random_vector_table[column], state->jitter_scale * segmentLength);
        if (!(state->flags & 0x80)) {
            float firstPhase = math_wrap_angle_to_pi(state->phase_a + (float)column * -1.780236005783081f);
            float first = state->amplitude * FastSin(firstPhase);
            phase = math_wrap_angle_to_pi(state->phase_b + (float)column * -1.5184365510940552f);
            vertical = segmentLength * (first * FastSin(phase));
        }
        if (!(state->flags & 0x100)) {
            angle = FastAddRotations(fast_arc_tan(tangent.f[0], tangent.f[1]), 1.5707964897155762f);
            magnitude = segmentLength * state->sway_scale * FastCos(phase);
            radial.f[0] = FastCos(angle) * magnitude;
            radial.f[1] = FastSin(angle) * magnitude;
            radial.f[2] = 0.0f;
        }
        for (row = 0; row < 4; row++) {
            qcopy_nc(&g_rope_strand_points[state->burst_count + row + 4][column], &g_rope_strand_points[state->burst_count + row][column]);
            if (column != 0 && column != state->count - 1) {
                if (!(state->flags & 0x40)) {
                    FastVecAdd(&g_rope_strand_points[state->burst_count + row + 4][column], &g_rope_strand_points[state->burst_count + row + 4][column], &jitter);
                    FastVecAdd(&g_rope_strand_points[state->burst_count + row][column], &g_rope_strand_points[state->burst_count + row][column], &jitter);
                }
                if (!(state->flags & 0x80))
                    g_rope_strand_points[state->burst_count + row + 4][column].f[2] += vertical;
                if (!(state->flags & 0x100))
                    FastVecAdd(&g_rope_strand_points[state->burst_count + row + 4][column], &g_rope_strand_points[state->burst_count + row + 4][column], &radial);
            }
        }
    }
}
