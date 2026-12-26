#include "common.h"
#include "structs/voice.h"
#include "game/audio.h"
#include "structs/hero.h"

extern Hero g_hero;

/* Keeps a sound slot playing the wanted object, starting a new sound if it changed or stopped. */
void snd_update_slot_object(int index, int wanted, int handle)
{
    VoicePoolRow *record = VOICE_ROW(g_hero.sound_slots[index]);

    if ((int)record->voice.moby != wanted || record->voice.state == VOICE_FREE)
        g_hero.sound_slots[index] = PlayMobySound(handle, 4, (void *)wanted);
    g_hero.sound_slot_mobys[index] = wanted;
}
