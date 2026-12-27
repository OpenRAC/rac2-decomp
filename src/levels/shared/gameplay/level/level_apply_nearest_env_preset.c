#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"

extern int g_environment_sample_count __attribute__((section(".sdata")));
typedef struct {
    int objectValue;
    unsigned short x, y, z;
    short audioMode, musicTrack;
    unsigned char nearIntensity, farIntensity;
    unsigned char r, g, b, audio1, audio2, audio3, audioEnabled;
    unsigned char fogR, fogG, fogB;
    short fogNear, fogFar;
    unsigned short reserved;
} EnvironmentPreset;
extern EnvironmentPreset *g_environment_samples __attribute__((section(".sdata")));
extern unsigned char g_fog_color_red_l00[] __attribute__((section(".sdata"))), g_fog_color_green_l00[] __attribute__((section(".sdata"))), g_fog_color_blue_l00[] __attribute__((section(".sdata")));
extern float g_fog_near_l00 __attribute__((section(".sdata"))), g_fog_far_l00 __attribute__((section(".sdata"))), g_fog_near_intensity_l00 __attribute__((section(".sdata")));
extern float g_fog_far_intensity_l00 __attribute__((section(".sdata")));

/* Applies the nearest preset within range, including its music and fog settings. */
void level_apply_nearest_env_preset(Moby *object)
{
    float position[4], delta[4];
    int i = 0, best = -1;
    float distance = 1000000.0f;
    if (g_environment_sample_count > 0) {
        do {
            EnvironmentPreset *row = (EnvironmentPreset *)(i * 32 + (int)g_environment_samples);
            float d;
            position[0] = row->x * 0.25f;
            position[1] = row->y * 0.25f;
            position[2] = row->z * 0.25f;
            FastVecSub(delta, object->position, position);
            d = vector_length_sq(delta);
            if (d < distance) {
                distance = d;
                best = i;
            }
            i++;
        } while (i < g_environment_sample_count);
    }
    if (best == -1 || distance > 400.0f)
        return;
    {
        EnvironmentPreset *row = (EnvironmentPreset *)(best * 32 + (int)g_environment_samples);
        gfx_pack_render_command_fields(object, ((row->b << 16) + (row->g << 8)) | row->r, 0, 0, 0);
    }
    *(int *)((char *)object + 0x38) = g_environment_samples[best].objectValue;
    {
        EnvironmentPreset *row = (EnvironmentPreset *)(best * 32 + (int)g_environment_samples);
        if (row->audioEnabled) {
            g_sound_state.reverb_depth = row->audioMode;
            g_sound_state.reverb_type = row->audio1;
            g_sound_state.reverb_delay = row->audio2;
            g_sound_state.reverb_feedback = row->audio3;
            g_sound_state.reverb_commands |= (REVERB_NEW_TYPE | REVERB_NEW_DELAY | REVERB_AUTO);
        }
    }
    snd_start_music_stream_no_loop(g_environment_samples[best].musicTrack, 1, 1024);
    {
        EnvironmentPreset *row = (EnvironmentPreset *)(best * 32 + (int)g_environment_samples);
        if (row->fogNear < row->fogFar) {
            g_fog_color_red_l00[0] = row->fogR;
            g_fog_color_green_l00[0] = row->fogG;
            g_fog_color_blue_l00[0] = row->fogB;
            {
                float near = row->fogNear * 1024.0f;
                float far = row->fogFar * 1024.0f;
                g_fog_near_l00 = near;
                g_fog_far_l00 = far;
            }
            g_fog_near_intensity_l00 = row->nearIntensity;
            g_fog_far_intensity_l00 = row->farIntensity;
            UpdateFog();
        }
    }
}
