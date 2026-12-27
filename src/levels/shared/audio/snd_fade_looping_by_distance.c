#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

extern const char g_str_sound_fade_debug[];
extern void STUB_printf(const char *, ...);
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 near_distance;
    /* 0x14 */ f32 far_distance;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ s32 unk_20;
} SndFadeLoopingByDistanceState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 high;
} SndFadeLoopingByDistanceDefinition;

/* The sound table owner has unknown complete extent. Retail indexes 112-byte
 * records and accesses halfword +0x7e and words +0x84/+0x88 of that address view.
 * The two local vectors and the state's first vector are 16-byte aligned by the
 * retail lq/sq contract; no extra object extent or zero initialization is assumed. */
/* Fades a looping sound up or down to match how far away it is, and returns 1 (louder), 2 (quieter), 0 (no change) or -1 (sound is gone). */
int snd_fade_looping_by_distance(Moby *owner, SndFadeLoopingByDistanceState *state, int low, int high, float distance)
{
    Vec4 position;
    Vec4 difference;
    VoicePoolRow *record;
    SndFadeLoopingByDistanceDefinition *definition;
    int id, current, value;
    float near_distance, far_distance;
    if (state->unk_1C != owner) return -1;
    record = VOICE_ROW(state->unk_20);
    if (record->voice.moby != owner) return -1;
    id = record->voice.sound;
    if (id != state->unk_18) return -1;
    definition = ((unsigned char *)owner->pclass->sounds) + id * 32;
    if (low == -100000) low = definition->unk_10;
    if (high == -100000) high = definition->high;
    current = record->voice.pitch_bend;
    far_distance = state->far_distance;
    near_distance = state->near_distance;
    if (distance < -999.0f) {
        FastVecSub(&difference, owner->position, state);
        position.q = difference.q;
        distance = FastVecLength(&position);
    }
    value = (int)(((float)(high - low) / (far_distance - near_distance)) * (distance - near_distance) + (float)low);
    vec_copy(state, owner->position);
    if (current < value && current < high) {
        int delta = value - current;
        int step = delta < 251 ? delta : 250;
        int next;
        VoicePoolRow *entry;
        if (step < 50) step = delta;
        entry = VOICE_ROW(state->unk_20);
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
        entry = VOICE_ROW(state->unk_20);
        next = entry->voice.pitch_bend - step;
        if (next > low) entry->voice.pitch_bend = next;
        else entry->voice.pitch_bend = low;
        STUB_printf(g_str_sound_fade_debug, value);
        return 2;
    }
    return 0;
}
