#include "names.h"
/* func_PAL_L06_003FEA78, the PAL copy of func_L06_003FB050: the same C, where expr 0.016666668f becomes 0.02f; scale *(int *)(state + 0x74); scale *(int *)(state + 0x78). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RisingPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ s32 handle;
} RisingPlatformVars;

typedef float Vector[4] __attribute__((aligned(16)));
extern char g_sound_state[];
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
void rising_l06_platform_update_pal(Moby *moby)
{
    Vector old_position, old_rotation, delta;
    RisingPlatformVars *state = moby->pvars;
    int handle, phase, brightness;
    float time, wave;
    unsigned int selection;
    qcopy(old_position, moby->position);
    qcopy(old_rotation, moby->rot);
    selection = moby->state;
    switch (selection) {
    case 0:
    state->unk_7C = state->unk_78;
    state->unk_5C |= 1;
    qcopy(state->unk_90, moby->position);
    qcopy(state->unk_80, state->unk_90);
    state->unk_80[2] = state->unk_90[2] - state->unk_68;
    state->unk_60 = (((int)(state->unk_74) * 5 + 2) / 6);
    moby->state = 1;
    state->handle = -1;
    state->unk_64 = 0;
    goto done;
    case 1:
    handle = state->handle;
    if (handle != -1) {
        char *sound = g_sound_state + handle * 0x70;
        if (*(char **)(sound + 0x88) == moby && *(unsigned char *)(sound + 0x74))
            snd_stop_voice(handle);
    }
    state->handle = -1;
    if (hero_is_current_selected_id(moby)) {
        if (moby->position[2] == state->unk_90[2])
            moby_set_state(moby, 2, -1);
        else
            moby_set_state(moby, 3, -1);
    }
    if (moby->position[2] - ((PlayerPosition *)&g_hero)->position[2] > 3.0f &&
        moby->position[2] == state->unk_90[2])
        moby_set_state(moby, 2, -1);
    else if (moby->position[2] - ((PlayerPosition *)&g_hero)->position[2] < -3.0f &&
             moby->position[2] == state->unk_80[2])
        moby_set_state(moby, 3, -1);
    goto done;
    case 2:
    if (moby->position[2] <= state->unk_80[2]) {
    handle = state->handle;
    if (handle != -1) {
        char *sound = g_sound_state + handle * 0x70;
        if (*(char **)(sound + 0x88) == moby && *(unsigned char *)(sound + 0x74))
            snd_stop_voice(handle);
    }
    state->handle = -1;
        if (!hero_is_current_selected_id(moby))
            moby->state = 1;
        goto done;
    }
    if (coll_test_point(moby->position, 1, moby, 2.1f) &&
        !(moby->position[2] <= ((PlayerPosition *)&g_hero)->position[2]) &&
        (!g_hit_l06_result || *(short *)(g_hit_l06_result + 0xAA) != 0xEA3))
        goto stop;
    {
        char *sound = g_sound_state + state->handle * 0x70;
    if (*(char **)(sound + 0x88) != moby || !*(unsigned char *)(sound + 0x74))
        state->handle = PlayMobySound(0, 4, moby);
    }
    math_step_value_toward_target(&moby->position[2], &state->unk_64, state->unk_80[2],
                  0.0028000001f, 0.0024f, 0.120000005f);
    goto done;
    case 3:
    math_step_value_toward_target(&moby->position[2], &state->unk_64, state->unk_90[2],
                  0.0028000001f, 0.0024f, 0.120000005f);
    if (moby->position[2] >= state->unk_90[2]) {
    handle = state->handle;
    if (handle != -1) {
        char *sound = g_sound_state + handle * 0x70;
        if (*(char **)(sound + 0x88) == moby && *(unsigned char *)(sound + 0x74))
            snd_stop_voice(handle);
    }
    state->handle = -1;
        if (!hero_is_current_selected_id(moby)) {
            state->unk_60 = (((int)(state->unk_74) * 5 + 2) / 6);
            (state->unk_78)--;
            moby->state = 1;
        }
    } else {
        char *sound = g_sound_state + state->handle * 0x70;
        if (*(char **)(sound + 0x88) != moby || !*(unsigned char *)(sound + 0x74))
            state->handle = PlayMobySound(0, 4, moby);
    }
    goto done;
stop:
    case 4:
    handle = state->handle;
    if (handle != -1) {
        char *sound = g_sound_state + handle * 0x70;
        if (*(char **)(sound + 0x88) == moby && *(unsigned char *)(sound + 0x74))
            snd_stop_voice(handle);
    }
    state->handle = -1;
    }
done:
    time = (float)g_game_l06_frame_counter * (0.02f);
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
    FastVecSub(delta, moby->position, old_position);
    mat_combine_and_store((char *)state + 0x20, delta, old_rotation, moby->rot);
}
