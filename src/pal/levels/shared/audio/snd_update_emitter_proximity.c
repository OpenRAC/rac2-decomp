#include "common.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/voice.h"
extern char g_camera_l00_position[];
extern char *g_slot_table __attribute__((section(".sdata")));

/* Starts the emitter's sound when the listener comes within its radius and stops it once the listener is one unit past it (PAL: 50 Hz timings). */
void snd_update_emitter_proximity_pal(char *emitter) {
    int *state = *(int **)(emitter + 8);
    unsigned int flags;
    float distance;
    if (state[0] < 0) return;
    distance = fast_vec_dist(g_camera_l00_position, emitter + 0x40);
    if (distance < *(float *)(emitter + 0xc)) {
        VoicePoolRow *slot;
        flags = 0;
        if (*(u8 *)(g_slot_table + state[0] * 32 + 0x18)) flags |= 4;
        slot = VOICE_ROW(state[4]);
        if ((char *)slot->voice.owner_context == emitter && slot->voice.state) return;
        if (fast_dec_word_timer(state + 3)) {
            state[4] = snd_start_from_table_entry(state[0], flags, emitter, 0x400);
            if (state[2] > 0) state[3] = (int)((state[1] + math_random_int_below(state[2] - state[1])) * 5e+01f);
        }
    } else if (*(float *)(emitter + 0xc) + 1.0f < distance) {
        VoicePoolRow *slot;
        int index = state[4];
        if (index != -1) {
            slot = VOICE_ROW(index);
            if ((char *)slot->voice.owner_context == emitter && slot->voice.state) snd_stop_voice(index);
        }
        state[4] = -1;
    }
}


