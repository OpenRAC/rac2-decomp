#include "common.h"
#include "structs/voice.h"
#include "structs/music.h"
#include "vector_math.h"
#include "structs/disc_table.h"

typedef struct { u8 pad[0x1a]; unsigned short flags; u8 rest[4]; } StreamSoundDef;

extern DiscTable g_disc_table;
extern u8 g_stream_sound_table[];
extern u8 g_language[] __attribute__((sda));
extern u8 g_stream_sound_def[32] __attribute__((sda));
extern int snd_find_free_voice(void *);
extern void request_store_result_and_advance(int, long);
extern void snd_PlayVAGStreamByLocEx_CB(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);

/* Starts a sound on the second stream channel by id, picking the right language, and attaches it to an object if given. */
void snd_play_stream_by_id(int id, int mode, void *object, int volume)
{
    int first, second, flags = 2, slot, bits;
    VoicePoolRow *sound;

    if (g_music_state.secondary.handle) return;
    first = 0;
    second = 0;
    if (id >= 6000) {
        int lang, offset;
        lang = g_language[0];
        if (lang) lang--;
        offset = ((int (*)[256])g_disc_table.help_speech)[lang][id - 6000];
        if (offset) first = offset + g_disc_table.speech_base;
        flags = 6;
    } else if (id >= 5000) {
        int offset = g_disc_table.scene_music[id - 5000].sector;
        if (offset) first = g_disc_table.scene_base + offset;
    } else if (id >= 4000) {
        if (((int (*)[83])g_disc_table.scenes)[id - 4000][g_language[0] * 2]) {
            int offset2;
            /* scene_base through the struct puts the table's own address in a register before the
               second entry is read, so cse builds that entry's address in full, as retail does,
               instead of as the first entry's address plus 4. */
            first = g_disc_table.scene_base
                + ((int (*)[83])g_disc_table.scenes)[id - 4000][g_language[0] * 2];
            offset2 = ((int (*)[83])g_disc_table.scenes)[id - 4000][g_language[0] * 2 + 1];
            second = offset2 ? g_disc_table.scene_base + offset2 : 0;
        }
    } else if (id >= 3000) {
        int offset = g_disc_table.level_sounds[id - 3000].sector;
        if (offset) first = g_disc_table.level_sound_base + offset;
    } else if (id >= 2000) {
        int lang, offset;
        lang = g_language[0];
        if (lang) lang--;
        offset = g_disc_table.level_sounds[id - 2000 + lang].sector;
        if (offset) first = g_disc_table.level_sound_base + offset;
    } else if (id >= 1000) {
        int lang, offset;
        lang = g_language[0];
        if (lang) lang--;
        offset = g_disc_table.speech[id - 1000 + lang];
        if (offset) first = g_disc_table.speech_base + offset;
    } else {
        if (((int (*)[83])g_stream_sound_table)[id][g_language[0] * 2]) {
            int offset2 = ((int (*)[83])g_stream_sound_table)[id][g_language[0] * 2 + 1];
            first = *(int *)(g_stream_sound_table - 4) + ((int (*)[83])g_stream_sound_table)[id][g_language[0] * 2];
            second = offset2 ? *(int *)(g_stream_sound_table - 4) + offset2 : 0;
        }
    }
    if (!first) return;
    g_music_state.secondary.handle = STREAM_PENDING;
    g_music_state.secondary.state = STREAM_STARTING;
    g_music_state.secondary.track = id;
    g_music_state.secondary.flags = mode;
    g_music_state.secondary.poll_interval = 10;
    g_music_state.secondary.remaining_time = 48000;
    g_music_state.secondary.volume = volume;
    g_music_state.secondary.crossfade_enabled = 0;
    g_music_state.secondary.object = object;
    g_music_state.secondary.slot = snd_find_free_voice(object);
#ifdef OPENRAC_HOSTGEN
    /* OpenRAC: snd_find_free_voice returns 52 when no slot is free; retail then writes past the
       52 rows. The port takes it as no slot. */
    if (g_music_state.secondary.slot >= 52)
        g_music_state.secondary.slot = -1;
#endif
    if (g_music_state.secondary.slot >= 0) {
        slot = g_music_state.secondary.slot;
        sound = VOICE_ROW(slot);
        sound->voice.definition = g_stream_sound_def;
        sound->voice.number = ((StreamSoundDef *)g_stream_sound_def)->flags;
        sound->voice.sound = -1;
        sound->voice.volume = volume;
        sound->voice.moby = object;
        sound->voice.owner_context = 0;
        bits = 0;
        qzero_nc((unsigned char *)g_sound_state.voices[slot].position_offset.i);
        if (object) {
            qcopy_nc((unsigned char *)g_sound_state.voices[slot].position.i, (u8 *)object + 0x10);
            g_sound_state.voices[slot].position.f[2] += 1.0f;
        } else {
            bits = 0x11;
            vec_clear_128((unsigned char *)g_sound_state.voices[slot].position.i);
        }
        {
            VoicePoolRow *anchor = VOICE_ROW(slot);
            anchor->voice.handle = VOICE_PENDING;
            anchor->voice.flags = bits;
            anchor->voice.state = VOICE_OF_STREAM;
            anchor->voice.pitch_bend = 0;
            anchor->voice.occlusion_history_position = 0;
        }
    }
    snd_PlayVAGStreamByLocEx_CB(first, second, 0, 0, g_music_state.secondary.volume, 0, flags, 0, 0, 1,
                  request_store_result_and_advance, (unsigned int)&g_music_state.secondary.handle);
}
