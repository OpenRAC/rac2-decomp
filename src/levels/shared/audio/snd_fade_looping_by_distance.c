#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;
extern const char g_str_sound_fade_debug[];
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void STUB_printf(const char *, ...);
/* The sound table owner has unknown complete extent. Retail indexes 112-byte
 * records and accesses halfword +0x7e and words +0x84/+0x88 of that address view.
 * The two local vectors and the state's first vector are 16-byte aligned by the
 * retail lq/sq contract; no extra object extent or zero initialization is assumed. */
/* Fades a looping sound up or down to match how far away it is, and returns 1 (louder), 2 (quieter), 0 (no change) or -1 (sound is gone). */
int snd_fade_looping_by_distance(Moby *owner, unsigned char *state, int low, int high, float distance)
{
    Vec4 position;
    Vec4 difference;
    VoicePoolRow *record;
    unsigned char *definition;
    int id, current, value;
    float near_distance, far_distance;
    if (*(void **)(state + 0x1c) != owner) return -1;
    record = VOICE_ROW(*(int *)(state + 0x20));
    if (record->voice.moby != owner) return -1;
    id = record->voice.sound;
    if (id != *(int *)(state + 0x18)) return -1;
    definition = ((unsigned char *)owner->pclass->sounds) + id * 32;
    if (low == -100000) low = *(int *)(definition + 0x10);
    if (high == -100000) high = *(int *)(definition + 0x14);
    current = record->voice.pitch_bend;
    far_distance = *(float *)(state + 0x14);
    near_distance = *(float *)(state + 0x10);
    if (distance < -999.0f) {
        FastVecSub(&difference, owner->position, state);
        position.q = difference.q;
        distance = FastVecLength(&position);
    }
    value = (int)(((float)(high - low) / (far_distance - near_distance)) * (distance - near_distance) + (float)low);
    *(VecQuad *)state = *(VecQuad *)owner->position;
    if (current < value && current < high) {
        int delta = value - current;
        int step = delta < 251 ? delta : 250;
        int next;
        VoicePoolRow *entry;
        if (step < 50) step = delta;
        entry = VOICE_ROW(*(int *)(state + 0x20));
        next = entry->voice.pitch_bend + step;
        if (next < high) entry->voice.pitch_bend = next;
        else entry->voice.pitch_bend = high;
        return 1;
    }
    if (value < current && low < current) {
        int delta = current - value;
        int step = delta < 251 ? delta : 250;
        int next;
        VoicePoolRow *entry;
        if (step < 50) step = delta;
        entry = VOICE_ROW(*(int *)(state + 0x20));
        next = entry->voice.pitch_bend - step;
        if (next > low) entry->voice.pitch_bend = next;
        else entry->voice.pitch_bend = low;
        STUB_printf(g_str_sound_fade_debug, value);
        return 2;
    }
    return 0;
}
