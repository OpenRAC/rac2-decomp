#include "common.h"
#include "structs/voice.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;

/* Gives a sound voice a position offset from its owner and marks the voice to use it. */
int snd_set_voice_offset(int voiceIndex, char *offsetVector) {
    int off = voiceIndex * 0x70;
    char *voice = (char *)((u8 *)&g_sound_state + (off) * 1);
    char *offsetBase = (char *)g_sound_state.voices[0].position_offset.i;

    voice[0x75] |= 0x40;
    *(VecQuad *)(offsetBase + off) = *(VecQuad *)offsetVector;
    return 1;
}
