#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "structs/hero.h"
/* pushable_moby_update_pal, the PAL copy of pushable_moby_update: the same C, where 0.53333336f
   becomes 0.64000005f; 0.013888889f becomes 0.020000001f; 0.26666668f becomes 0.32000002f;
   0.06666667f becomes 0.080000006f; 0.0055555557f becomes 0.008f; 0.13333334f becomes
   0.16000001f; 0.0027777778f becomes 0.004f. */
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"

typedef struct {
    Vec4 velocity;
    char pad10[0x10];
    int flags;
    char pad24[0xC];
    int frame;
    float gain;
    float distance;
    int pad3C;
    int sound;
} MotionState;
typedef struct { Vec4 forward[4]; Vec4 inverse[4]; } MotionPath;

extern Hero motionHero __asm__("D_00189E20");
typedef struct {
    char pad00[0x30];
    float hitX;
    float hitY;
} MotionCollision;
extern MotionCollision motionCollision __asm__("D_L01_001BF900");

extern int g_oozla_intro_stage[] __attribute__((sda));
extern MotionPath *g_swamp_patrol_positions[] __attribute__((sda));
extern float g_ground_l01_height;
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern int coll_capsule(void *, float, float, int, void *);
extern int moby_push_out_of_wall(void *, void *, void *, void *);

static inline void MotionLandingSpeed(float *speed, float rising, float falling)
{
    if (0 < *speed) {
        *speed = rising;
    } else {
        *speed = falling;
    }
}

/* Moves a crate-like moby that the hero can push or drag: applies friction, gravity, pushback from walls and plays its sliding sound (PAL: 50 Hz rates). */
void pushable_moby_update_pal(Moby *moby, MotionState *state, int path, float height, float radius, float extent)
{
    Vec4 old, start, delta, turn, target, change, samples[8], matrix[3], actual;
    float speed, gain, limit, accel, ground;
    int i, handle;
    int phase = g_oozla_intro_stage[0];

    if ((phase & 15) == (((int)moby >> 8) & 15)) {
        float dist = fast_vec_dist(motionHero.motion.pos, moby->position);

        if (moby->flags & 0x1000) {
            if (state->distance < dist) {
                moby->flags &= 0xEFFF;
            }
        } else if (dist < state->distance) {
            moby->flags |= 0x1000;
        }
    }
    qcopy(&old, moby->position);
    if (motionHero.lock_moby == moby) {
        qcopy(&start, moby->position);
        start.f[2] += 0.5f;
        if (CollLine(&start, motionHero.motion.body_center, 2, moby, 0)) {
            motionHero.lock_moby = 0;
        }
        FastVecSub(&delta, moby->position, motionHero.motion.pos);
        if (state->frame != -1 && IsPointInCuboid(moby->position, state->frame)) {
            matrix_mul_vec3(&delta, &delta, g_swamp_patrol_positions[0][state->frame].inverse);
            delta.f[1] = 0;
            matrix_mul_vec3(&delta, &delta, g_swamp_patrol_positions[0][state->frame].forward);
        }
        gain = 4.0f;
        if (state->gain != 0) {
            gain = state->gain;
        }
        vec_set_length_xy(&delta, &delta, gain);
        FastVecAdd(&delta, &delta, motionHero.motion.pos);
        vec_scale_to_length(&turn, motionHero.rot_matrix, gain);
        FastVecAdd(&turn, &turn, motionHero.motion.pos);
        turn.f[2] = delta.f[2];
        lerp_vector(&delta, &delta, &turn, 0.5f);
        FastVecSub(&delta, &delta, motionHero.motion.pos);
        vec_scale_to_length(&delta, &delta, gain);
        FastVecAdd(&delta, &delta, motionHero.motion.pos);
        if (state->flags & 4) {
            gain = vec_distance_xy(moby->position, &delta) * PAL_SPEED(PER_SEC(32));
            accel = PAL_ACCEL(PER_SEC_SQ(50));
            limit = PAL_SPEED(PER_SEC(16));
        } else {
            gain = vec_distance_xy(moby->position, &delta) * PAL_SPEED(PER_SEC(4));
            accel = PAL_ACCEL(PER_SEC_SQ(20));
            limit = PAL_SPEED(PER_SEC(8));
        }
        if (limit < gain) {
            gain = limit;
        }
        FastVecSub(&target, &delta, moby->position);
        target.f[2] = 0;
        vec_scale_to_length(&target, &target, gain);
        FastVecSub(&change, &target, state);
        vec_clamp_length(&change, accel);
        state->velocity.f[0] += change.f[0];
        state->velocity.f[1] += change.f[1];
    } else {
        speed = FastVecLength(state);
        ApproachValue(&speed, 0, PAL_ACCEL(PER_SEC_SQ(10)));
        vec_scale_to_length(state, state, speed);
    }
    if (0.001f < FastVecLength(state)) {
        if (!(state->flags & 2)) {
            qcopy(&start, moby->position);
            qcopy(&delta, moby->position);
            start.f[2] += 0.25f;
            delta.f[2] -= 1;
            ground = 0;
            if (CollLine(&start, &delta, 16, moby, 0)) {
                ground = g_ground_l01_height;
            }
            if (moby->position[2] < ground) {
                moby->position[2] = ground;
                MotionLandingSpeed(&state->velocity.f[2], 0, 0);
            } else {
                state->velocity.f[2] -= PAL_ACCEL(PER_SEC_SQ(20));
            }
        }
        if (!(state->flags & 4) && vec_distance_xy(moby->position, motionHero.motion.pos) < radius + 2.5f) {
            float toward;

            FastVecSub(&start, motionHero.motion.pos, moby->position);
            start.f[2] = 0;
            vec_scale_to_length(&start, &start, 1);
            toward = FastVecDot(&start, state);
            if (0 < toward) {
                vec_scale_to_length(&delta, &start, -toward);
                FastVecAdd(state, state, &delta);
            }
        }
        turn.q = 0;
        turn.f[2] = DEG(45);
        FastVecAdd(moby->position, moby->position, state);
        qcopy(&delta, moby->position);
        delta.f[2] += 0.25f;
        euler_rotation_basis(matrix, &turn);
        vec_set_length_xy(&start, state, radius);
        for (i = 0; i < 8; i++) {
            matrix_mul_vec3(&start, &start, matrix);
            FastVecAdd(&samples[i], moby->position, &start);
            samples[i].f[2] += 0.25f;
            moby_push_out_of_wall(moby, state, &delta, &samples[i]);
        }
        FastVecScale(&target, state, 5);
        FastVecAdd(&target, &target, moby->position);
        target.f[2] += radius;
        coll_sweep_from_object(moby, &target, 0x4000000, 0, 1, 0, radius + 0.2f, 1, 1);
        qcopy(&change, moby->position);
        change.f[2] += height;
        if (coll_capsule(&change, radius, extent, 0, moby)) {
            moby->position[0] = motionCollision.hitX;
            moby->position[1] = motionCollision.hitY;
        }
        if (path != -1) {
            path_push_point_away(path, moby->position, moby->position, radius);
        }
        FastVecSub(&actual, moby->position, &old);
        gain = vec_length_xy(&actual);
        if (gain < vec_length_xy(state)) {
            state->velocity.f[0] = actual.f[0];
            state->velocity.f[1] = actual.f[1];
        }
        if (vec_length_xy(state) != 0) {
            VoicePoolRow *sound = VOICE_ROW(state->sound);

            if ((char *)sound->voice.moby != moby || !sound->voice.state) {
                state->sound = PlayMobySound(0, 4, moby);
            }
        } else {
            handle = state->sound;
            if (handle != -1) {
                VoicePoolRow *sound = VOICE_ROW(handle);

                if ((char *)sound->voice.moby == moby && sound->voice.state) {
                    snd_stop_voice(handle);
                }
            }
            state->sound = -1;
        }
    } else {
        handle = state->sound;
        if (handle != -1) {
            VoicePoolRow *sound = VOICE_ROW(handle);

            if ((char *)sound->voice.moby == moby && sound->voice.state) {
                snd_stop_voice(handle);
            }
        }
        state->sound = -1;
    }
}
