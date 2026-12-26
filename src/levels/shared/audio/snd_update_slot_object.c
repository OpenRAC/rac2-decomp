#include "common.h"
#include "structs/voice.h"

typedef struct {
    u8 pad0[0x242C];
    int slot[9];
    int want[9];
} Owner;
extern Owner g_hero;
extern SoundVoices g_sound_state;
extern int PlayMobySound(int index, int mode, void *object);

/* Keeps a sound slot playing the wanted object, starting a new sound if it changed or stopped. */
void snd_update_slot_object(int index, int wanted, int handle)
{
    VoicePoolRow *record = VOICE_ROW(g_hero.slot[index]);

    if ((int)record->voice.moby != wanted || record->voice.state == VOICE_FREE)
        g_hero.slot[index] = PlayMobySound(handle, 4, (void *)wanted);
    g_hero.want[index] = wanted;
}
