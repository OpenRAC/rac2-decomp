#include "names.h"
/* func_PAL_L01_0031C9C0, the PAL copy of func_L01_0031AB20: the same C, where 0.5333333611f
   becomes 0.64000005f; 0.01388888899f becomes 0.020000001f; 0.2666666806f becomes 0.32000002f;
   0.06666667014f becomes 0.080000006f; 0.00555555569f becomes 0.008f; 0.1333333403f becomes
   0.16000001f; 0.002777777845f becomes 0.004f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"

extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

extern void matrix_mul_vec3(void *, void *, void *);


typedef struct {
    Vec4 motion;
    char pad10[0x70];
    Vec4 position;
    char pad90[0x50];
    Vec4 probeEnd;
    char padF0[0x4D0];
    char *held;
} MotionHero;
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

extern MotionHero motionHero __asm__("D_00189E20");
typedef struct {
    char pad00[0x30];
    float hitX;
    float hitY;
} MotionCollision;
extern MotionCollision motionCollision __asm__("D_L01_001BF900");

extern SoundVoices g_sound_state;
extern int g_oozla_intro_stage[] __attribute__((sda));
extern MotionPath *g_swamp_patrol_positions[] __attribute__((sda));
extern float g_ground_l01_height;
extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void vec_clamp_length(void *, float);
extern int IsPointInCuboid(void *, int);
extern int path_push_point_away(int, void *, void *, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern int func_L00_002E0200(void *, float, float, int, void *);
extern int moby_push_out_of_wall(void *, void *, void *, void *);

extern float vec_length_xy(void *);

extern void FastVecScale(void *, void *, float);

extern int CollLine(void *, void *, int, void *, int);


extern f32 ApproachValue(void *, float, float);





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
        float dist = fast_vec_dist(&motionHero.position, moby->position);

        if (moby->flags & 0x1000) {
            if (state->distance < dist) {
                moby->flags &= 0xEFFF;
            }
        } else if (dist < state->distance) {
            moby->flags |= 0x1000;
        }
    }
    qcopy(&old, moby->position);
    if (motionHero.held == moby) {
        qcopy(&start, moby->position);
        start.f[2] += 0.5f;
        if (CollLine(&start, &motionHero.probeEnd, 2, moby, 0)) {
            motionHero.held = 0;
        }
        FastVecSub(&delta, moby->position, &motionHero.position);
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
        FastVecAdd(&delta, &delta, &motionHero.position);
        vec_scale_to_length(&turn, &motionHero.motion, gain);
        FastVecAdd(&turn, &turn, &motionHero.position);
        turn.f[2] = delta.f[2];
        lerp_vector(&delta, &delta, &turn, 0.5f);
        FastVecSub(&delta, &delta, &motionHero.position);
        vec_scale_to_length(&delta, &delta, gain);
        FastVecAdd(&delta, &delta, &motionHero.position);
        if (state->flags & 4) {
            gain = vec_distance_xy(moby->position, &delta) * 0.64000005f;
            accel = 0.020000001f;
            limit = 0.32000002f;
        } else {
            gain = vec_distance_xy(moby->position, &delta) * 0.080000006f;
            accel = 0.008f;
            limit = 0.16000001f;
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
        ApproachValue(&speed, 0, 0.004f);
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
                state->velocity.f[2] -= 0.008f;
            }
        }
        if (!(state->flags & 4) && vec_distance_xy(moby->position, &motionHero.position) < radius + 2.5f) {
            float toward;

            FastVecSub(&start, &motionHero.position, moby->position);
            start.f[2] = 0;
            vec_scale_to_length(&start, &start, 1);
            toward = FastVecDot(&start, state);
            if (0 < toward) {
                vec_scale_to_length(&delta, &start, -toward);
                FastVecAdd(state, state, &delta);
            }
        }
        turn.q = 0;
        turn.f[2] = 0.7853982449f;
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
        if (func_L00_002E0200(&change, radius, extent, 0, moby)) {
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
