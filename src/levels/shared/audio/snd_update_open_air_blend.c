#include "common.h"
#include "units.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"


extern struct {
    char prefix[0x140];
    float pos[4];
} D_L01_001B9380;


extern float g_open_air_blend __attribute__((sda));
extern float g_frame_delta_scale __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
} SndUpdateOpenAirBlendState;

/* Fades an ambient sound by how open to the sky the player's surroundings are. */
void snd_update_open_air_blend(char *moby)
{
    float sample[4], radius[4], axis[4];
    SndUpdateOpenAirBlendState *state = *(char **)(moby + 8);
    float exposedFraction = 0, angle = 0;

    radius[0] = 4;
    radius[1] = 0;
    radius[2] = 0;
    radius[3] = 1;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1;
    do {
        math_apply_axis_rotation_to_quat(sample, radius, axis, angle);
        FastVecAdd(sample, g_camera_l01.pos, sample);
        if (coll_get_heightmap_height(sample) < g_camera_l01.pos[2])
            exposedFraction += 0.05f;
        angle += 0.31415927f;
    } while (angle < (2 * PI));

    if (g_open_air_blend < exposedFraction)
        g_open_air_blend += g_frame_delta_scale * 0.2f;
    else
        g_open_air_blend -= g_frame_delta_scale * 0.75f;
    if (g_open_air_blend > 1)
        g_open_air_blend = 1;
    else if (g_open_air_blend < 0)
        g_open_air_blend = 0;

    if ((char *)g_sound_state.voices[state->unk_08].owner_context == moby &&
        g_sound_state.voices[state->unk_08].state)
        snd_set_slot_field(state->unk_08,
                         (int)((state->unk_04 + g_open_air_blend) /
                               (state->unk_04 + 1) * 1024));
    qcopy_nc(g_sound_state.voices[state->unk_08].position.f,
             g_camera_l01.pos);
    if ((char *)g_sound_state.voices[state->unk_08].owner_context != moby ||
        !g_sound_state.voices[state->unk_08].state)
        state->unk_08 = snd_start_from_table_entry(*(int *)state, 0x15, moby, 0x400);
}
