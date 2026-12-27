#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
/* snd_update_emitter_box_pal, the PAL copy of snd_update_emitter_box: the same C with the seconds-to-frames
   factor 60 becomes 50. */
/* Clamp the listener position to the emitter box and update its sound slot. */
#include "structs/voice.h"
extern char D_L00_001B8C80_1[];
extern char (*g_level_sounds_l00)[32] __attribute__((section(".sdata")));
void snd_update_emitter_box_pal(char *emitter)
{
    float sound_position[4] __attribute__((aligned(16)));
    float local_position[4] __attribute__((aligned(16)));
    int *params = *(int **)(emitter + 8);
    int play_flags = 8;
    VoicePoolRow *slot_data;
    FastVecSub(sound_position, D_L00_001B8C80_1 + 0x140, emitter + 0x40);
    sound_position[3] = 0;
    matrix_mul_vec3(local_position, sound_position, emitter + 0x50);
    if (math_fabs(local_position[0]) <= 1.0f && math_fabs(local_position[1]) <= 1.0f && math_fabs(local_position[2]) <= 1.0f) {
        qcopy(sound_position, D_L00_001B8C80_1 + 0x140);
    } else {
        if (local_position[0] > 1.0f) local_position[0] = 1.0f;
        else if (local_position[0] < -1.0f) local_position[0] = -1.0f;
        if (local_position[1] > 1.0f) local_position[1] = 1.0f;
        else if (local_position[1] < -1.0f) local_position[1] = -1.0f;
        if (local_position[2] > 1.0f) local_position[2] = 1.0f;
        else if (local_position[2] < -1.0f) local_position[2] = -1.0f;
        matrix_mul_vec3(sound_position, local_position, emitter + 0x10);
        FastVecAdd(sound_position, sound_position, emitter + 0x40);
    }
    slot_data = VOICE_ROW(params[4]);
    if (*(unsigned char *)(g_level_sounds_l00[params[0]] + 0x18)) play_flags = 12;
    if ((char *)slot_data->voice.owner_context != emitter || slot_data->voice.state == VOICE_FREE) {
        if (fast_dec_word_timer((char *)&params[3])) {
            params[4] = snd_start_from_table_entry(params[0], play_flags, emitter, 0x400);
            if (params[2] > 0) params[3] = (int)((params[1] + math_random_int_below(params[2] - params[1])) * 50.0f);
        } else params[4] = -1;
    }
    if (params[4] != -1) qcopy((char *)g_sound_state.voices[params[4]].position.i, sound_position);
}
