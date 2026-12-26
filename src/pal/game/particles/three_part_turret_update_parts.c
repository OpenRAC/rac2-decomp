#include "include_asm.h"

#include "common.h"
#include "pvars/three_part_turret.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern float FastAddRotations(float, float);
extern float math_fabs(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern int math_random_int_below(int);
extern int g_turret_random_range SDATA(D_001AFAFC);
extern void part_spawn_spark_pairs_pal(void *, int);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void gfx_update_color_fade_pal(void *, void *);
extern int FastDecTimer(void *);
extern SoundVoices g_sound_state;

/* Turns the three attached parts toward the target and throws sparks from them while active. It keeps a looping sound going, and stops it when the object is not active (PAL: 50 Hz timings). */
void three_part_turret_update_parts_pal(Moby *object)
{
    float axis[4];
    ThreePartTurretVars *state = object->pvars;
    if (object->behavior != 0 &&
        object->state != 3 &&
        object->behavior != 5 &&
        state->unk_294 == 0) {
        state->angle = FastAddRotations(state->angle, 0.3141593039035797f);
        if (0.00001f <= math_fabs(state->angle)) {
            char *target;
            target = (void *)state->target_270;
            math_build_axis_angle_quat(axis, target + 0xE0, state->angle);
            { char *row = ((char *)(void *)state->target_270) + 0xC0;
                vec_rotate_by_quaternion(row, row, axis); }
            { char *row = ((char *)(void *)state->target_270) + 0xD0;
                vec_rotate_by_quaternion(row, row, axis); }
            target = (void *)state->target_274;
            math_build_axis_angle_quat(axis, target + 0xE0, state->angle);
            { char *row = ((char *)(void *)state->target_274) + 0xC0;
                vec_rotate_by_quaternion(row, row, axis); }
            { char *row = ((char *)(void *)state->target_274) + 0xD0;
                vec_rotate_by_quaternion(row, row, axis); }
            target = (void *)state->target_278;
            math_build_axis_angle_quat(axis, target + 0xE0, state->angle);
            { char *row = ((char *)(void *)state->target_278) + 0xC0;
                vec_rotate_by_quaternion(row, row, axis); }
            { char *row = ((char *)(void *)state->target_278) + 0xD0;
                vec_rotate_by_quaternion(row, row, axis); }
        }
        /* Each snapshot is consumed by the immediately following opaque call;
         * no C memory access crosses the non-clobbering transfer. */
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(axis, ((char *)(void *)state->target_270) + 0x10);
            part_spawn_spark_pairs_pal(axis, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(axis, ((char *)(void *)state->target_274) + 0x10);
            part_spawn_spark_pairs_pal(axis, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(axis, ((char *)(void *)state->target_278) + 0x10);
            part_spawn_spark_pairs_pal(axis, 1);
        }
        if (!snd_is_voice_playing_for_owner((void *)state->target_278, state->sound))
            state->sound = PlayMobySound(0, 4, (void *)state->target_278);
    } else {
        int handle = state->sound;
        if (handle != -1) {
            VoicePoolRow *sound = VOICE_ROW(handle);
            if ((char *)sound->voice.moby == (void *)state->target_278 &&
                sound->voice.state != VOICE_FREE)
                snd_stop_voice(handle);
        }
        state->sound = -1;
    }
    gfx_update_color_fade_pal(object, (char *)state + 0x50);
    FastDecTimer((char *)state + 0x240);
    FastDecTimer((char *)state + 0x242);
    if (object->state_time < 0xFFFF)
        object->state_time += 1;
}

