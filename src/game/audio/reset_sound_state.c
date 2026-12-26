#include "common.h"
#include "structs/voice.h"

/* Resets the sound state at D_00188660 and reapplies its channel settings.
 * The four 16-byte blocks are cleared with the shared qzero helper, which is
 * why this function has a unit of its own (002E10B8.c defines its own types). */


extern SoundVoices g_sound_state;
extern int g_audio_mode_option __attribute__((sda));
extern int snd_StartSoundSystem(int);
extern void snd_SetPlaybackMode(int);
extern void snd_set_mixer_mode(int, int);
extern void snd_SetGroupVoiceRange(int, int, int);
extern void snd_set_default_group_volumes(void);
extern void snd_SetMasterVolume(int, int);
extern void snd_send_cmd96_with_settings(int, int *);


/* Clears the sound state and sets the volume and channel options again. */
void ResetSoundState(void)
{
    int i;
    u8 *slot;
    int settings[5];

    for (i = 0; i < 4; i++)
        qzero((unsigned char *)g_sound_state.listener_history[i].i);
    g_sound_state.listener_history_position = 0;
    g_sound_state.bank_loads = 0;
    /* 52 slots of 0x70 bytes follow the header. */
    slot = &g_sound_state;
    do {
        ((SoundVoices *)slot)->voices[0].handle = 0;
        ((SoundVoices *)slot)->voices[0].state = VOICE_FREE;
        slot += 0x70;
    } while ((int)slot < (int)&g_sound_state.voices[51].handle);
    snd_StartSoundSystem(2);
    snd_SetPlaybackMode(!g_audio_mode_option);
    snd_set_mixer_mode(0, 1);
    snd_SetGroupVoiceRange(1, 24, 47);
    snd_SetGroupVoiceRange(2, 24, 47);
    snd_SetGroupVoiceRange(4, 24, 47);
    snd_SetGroupVoiceRange(5, 24, 47);
    snd_SetGroupVoiceRange(6, 24, 47);
    snd_set_default_group_volumes();
    snd_SetMasterVolume(0, g_sound_state.group_volume[0]);
    snd_SetMasterVolume(1, g_sound_state.group_volume[1]);
    snd_SetMasterVolume(2, g_sound_state.group_volume[2]);
    snd_SetMasterVolume(3, g_sound_state.group_volume[3]);
    snd_SetMasterVolume(4, g_sound_state.group_volume[4]);
    snd_SetMasterVolume(5, g_sound_state.group_volume[5]);
    snd_SetMasterVolume(6, g_sound_state.group_volume[2]);
    settings[0] = 6;
    settings[1] = 59;
    settings[2] = 0x6666;
    settings[4] = settings[3] = 0x8000;
    snd_send_cmd96_with_settings(0, settings);
}
