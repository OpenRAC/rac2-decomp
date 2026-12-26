#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
extern SoundVoices g_sound_state;
/* Adapted from RAC1 sound.c's func_0022EB08 (GPL-3.0). */
extern int snd_find_free_voice(int);
extern void vec_clear_128(void *);
extern int math_random_int_below(int);
extern int snd_compute_voice_volume_from_distance(char *, char *);
/* Takes a free sound voice and sets it up to play the given sound, returning its number or -1. */
int AllocateSoundVoice(VoiceDefinition *definition, int flags, Moby *moby, int position, int volume)
{
    int inactive, index, result, pitch, max, min;
    VoicePoolRow *slot, *committed, *pitch_slot;
    inactive = definition->loops == 0;
    if (!(flags & VOICE_LOOPS)) {
        if ((inactive ^ 1) != 0) goto rejected;
    } else if (inactive) goto rejected;
    index = snd_find_free_voice((int)moby);
    if (index < VOICE_COUNT) {
        slot = VOICE_ROW(index);
        slot->voice.definition = definition;
        slot->voice.number = definition->number;
        slot->voice.angle = -1.0f;
        slot->voice.sound = -1;
        slot->voice.moby = 0;
        slot->voice.owner_context = 0;
        slot->voice.volume = volume;
        qzero_nc((float (*)[4])g_sound_state.voices[index].position_offset.i);
        if (!position) {
            if (!moby) goto clear_position;
        }
        if (moby) {
            qcopy((unsigned char *)g_sound_state.voices[index].position.i,moby->position);
            g_sound_state.voices[index].position.f[2] += 1.0f;
            goto calculate;
        }
        qcopy((unsigned char *)g_sound_state.voices[index].position.i,(void *)position);
        goto calculate;
clear_position:
        flags |= VOICE_FULL_VOLUME | VOICE_NO_PAN;
        vec_clear_128((unsigned char *)g_sound_state.voices[index].position.i);
calculate:
        if (flags & VOICE_FULL_VOLUME) goto direct;
        result = snd_compute_voice_volume_from_distance((char *)&g_sound_state.voices[index].handle,(char *)g_sound_state.voices[index].position.i);
        goto check;
direct:
        result = volume;
check:
        if (result < 32) {result=-1; return result;}
        committed = VOICE_ROW(index);
        committed->voice.flags=flags;
        committed->voice.state = VOICE_NEW;
        committed->voice.occlusion_history_position=0;
        max=definition->pitch_bend_max;
        min=definition->pitch_bend_min;
        if (max != min) pitch=math_random_int_below(max-min)+definition->pitch_bend_min;
        else pitch=max;
        pitch_slot=VOICE_ROW(index);
        pitch_slot->voice.pitch_bend=pitch;
        pitch_slot->voice.handle = VOICE_PENDING;
    } else {
        index=-1;
    }
    result=index;
    return result;
rejected:
    return -1;
}
