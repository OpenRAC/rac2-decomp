#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/math.h"
#include "vector_math.h"
/* rising_platform_update_l06_pal, the PAL copy of rising_platform_update_l06: the same C, where expr 0.016666668f becomes 0.02f; scale *(int *)(state + 0x74); scale *(int *)(state + 0x78). */
#include "pvars/rising_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { unsigned char prefix[0x80]; Vector position; } PlayerPosition;
extern CollisionHit g_collision_hit_l06;
extern int g_level_frame_count_l06 MACRO_ADDR;

/* Raise and lower a platform while maintaining its motion sound. */
void rising_platform_update_l06_pal(Moby *moby)
{
    Vector oldPosition, oldRotation, delta;
    RisingPlatformVars *state = moby->pvars;
    int handle, phase, brightness;
    float time, wave;
    unsigned int selection;
    qcopy(oldPosition, moby->position);
    qcopy(oldRotation, moby->rot);
    selection = moby->state;
    switch (selection) {
    case 0:
    state->hold_frames = state->start_hold;
    state->ride.flags |= 1;
    qcopy(state->home, moby->position);
    qcopy(state->goal, state->home);
    state->goal[2] = state->home[2] - state->rise_height;
    state->wait_frames = PAL_FRAMES(state->start_wait);
    moby->state = 1;
    state->handle = -1;
    state->velocity = 0;
    break;
    case 1:
    handle = state->handle;
    if (handle != -1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->handle = -1;
    if (hero_is_current_selected_id(moby)) {
        if (moby->position[2] == state->home[2])
            moby_set_state(moby, 2, -1);
        else
            moby_set_state(moby, 3, -1);
    }
    if (moby->position[2] - ((PlayerPosition *)&g_hero)->position[2] > 3.0f &&
        moby->position[2] == state->home[2])
        moby_set_state(moby, 2, -1);
    else if (moby->position[2] - ((PlayerPosition *)&g_hero)->position[2] < -3.0f &&
             moby->position[2] == state->goal[2])
        moby_set_state(moby, 3, -1);
    break;
    case 2:
    if (moby->position[2] <= state->goal[2]) {
    handle = state->handle;
    if (handle != -1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->handle = -1;
        if (!hero_is_current_selected_id(moby))
            moby->state = 1;
        break;
    }
    if (coll_test_point(moby->position, 1, moby, 2.1f) &&
        !(moby->position[2] <= ((PlayerPosition *)&g_hero)->position[2]) &&
        (!(char *)g_collision_hit_l06.moby || g_collision_hit_l06.moby->oclass != MOBY_CLASS_GUARD))
        goto stop;
    {
        VoicePoolRow *sound = VOICE_ROW(state->handle);
    if ((char *)sound->voice.moby != moby || !sound->voice.state)
        state->handle = PlayMobySound(0, 4, moby);
    }
    math_step_value_toward_target(&moby->position[2], &state->velocity, state->goal[2],
                  PAL_ACCEL(PER_SEC_SQ(7)), PAL_ACCEL(PER_SEC_SQ(6)), 0.120000005f);
    break;
    case 3:
    math_step_value_toward_target(&moby->position[2], &state->velocity, state->home[2],
                  PAL_ACCEL(PER_SEC_SQ(7)), PAL_ACCEL(PER_SEC_SQ(6)), 0.120000005f);
    if (moby->position[2] >= state->home[2]) {
    handle = state->handle;
    if (handle != -1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->handle = -1;
        if (!hero_is_current_selected_id(moby)) {
            state->wait_frames = PAL_FRAMES(state->start_wait);
            state->start_hold--;
            moby->state = 1;
        }
    } else {
        VoicePoolRow *sound = VOICE_ROW(state->handle);
        if ((char *)sound->voice.moby != moby || !sound->voice.state)
            state->handle = PlayMobySound(0, 4, moby);
    }
    break;
stop:
    case 4:
    handle = state->handle;
    if (handle != -1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->handle = -1;
    }
    time = (float)g_level_frame_count_l06 * (0.02f);
    phase = time;
    wave = time - (float)phase;
    if (!(phase & 1))
        wave = 1.0f - wave;
    brightness = (int)(wave * 255.0f);
    {
        int hi = (brightness << 8) | 0x7F000000;
        int mid = (brightness << 16) | hi;
        moby->glow_color = mid | brightness;
    }
    FastVecSub(delta, moby->position, oldPosition);
    moby_ride_from_poses(&state->ride, delta, oldRotation, moby->rot);
}
