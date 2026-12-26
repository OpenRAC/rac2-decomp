#include "common.h"
#include "pvars/rising_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern SoundVoices g_sound_state;
typedef struct { unsigned char prefix[0x80]; Vector position; } PlayerPosition;
extern char *g_hit_l06_result;
extern int g_game_l06_frame_counter MACRO_ADDR;
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern int hero_is_current_selected_id(void *);
extern void moby_set_state(void *, int, int);
extern int coll_test_point(void *, int, void *, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Raise and lower a platform while maintaining its motion sound. */
void rising_l06_platform_update(Moby *moby)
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
    state->wait_frames = state->start_wait;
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
        (!g_hit_l06_result || *(short *)(g_hit_l06_result + 0xAA) != 0xEA3 /* moby class 3747 */))
        goto stop;
    {
        VoicePoolRow *sound = VOICE_ROW(state->handle);
    if ((char *)sound->voice.moby != moby || !sound->voice.state)
        state->handle = PlayMobySound(0, 4, moby);
    }
    math_step_value_toward_target(&moby->position[2], &state->velocity, state->goal[2],
                  0.001944444492f, 0.001666666707f, 0.1000000089f);
    break;
    case 3:
    math_step_value_toward_target(&moby->position[2], &state->velocity, state->home[2],
                  0.001944444492f, 0.001666666707f, 0.1000000089f);
    if (moby->position[2] >= state->home[2]) {
    handle = state->handle;
    if (handle != -1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->handle = -1;
        if (!hero_is_current_selected_id(moby)) {
            state->wait_frames = state->start_wait;
            (state->start_hold)--;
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
    time = (float)g_game_l06_frame_counter * (1.0f / 60.0f);
    phase = (int)time;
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
    mat_combine_and_store(&state->ride, delta, oldRotation, moby->rot);
}
