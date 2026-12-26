#include "include_asm.h"

#include "common.h"
#include "pvars/sliding_part.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern SoundVoices g_sound_state;
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, char *);
extern int g_moby_l11_table __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float vec_distance_xy(void *, void *);
/* Stops the object's sound if its slot still belongs to it, then forgets the slot. */
static inline void stop_owned_sound(SlidingPartVars *state, char *moby)
{
    int slot = state->sound;

    if (slot != -1) {
        VoicePoolRow *entry = VOICE_ROW(slot);

        if ((char *)entry->voice.moby == moby && entry->voice.state)
            snd_stop_voice(slot);
    }
    state->sound = -1;
}
extern void snd_stop_voice(int a);
extern int PlayMobySound(int index, int a1, char *a2);

/* Five-stage mover driven by the parent's state byte: when the parent reaches 2 it starts its
   sound and moves out along its +0xE0 direction over half a turn (pi/120 a frame); when the
   parent leaves 2 it does the same back, only while g_hero.motion.pos is more than 6 away, and at a
   full turn returns to its saved position and waits again. */
void sliding_part_update_pal(Moby *moby)
{
    SlidingPartVars *state = moby->pvars;
    char *parent = (char *)(g_moby_l11_table + (state->linked_moby << 8));
    float offset[4];

    switch (moby->state) {
    case 0:
        moby->state = 1;
        state->wave_phase = 3.1415927f;
        state->phase = 0;
        qcopy(state->home, moby->position);
        moby->flags |= 0x800;
    case 1:
        if (*(unsigned char *)(parent + 0x20) == 2) {
            VoicePoolRow *entry = VOICE_ROW(state->sound);

            if ((char *)entry->voice.moby != moby || !entry->voice.state)
                state->sound = PlayMobySound(0, 4, moby);
            moby->state = 2;
            state->wave_phase = 3.1415927f;
            state->phase = 0;
        } else {
            stop_owned_sound(state, moby);
        }
        break;
    case 2:
        state->phase += 0.031415932f;
        state->wave_phase = FastAddRotations(state->wave_phase, 0.031415932f);
        if (state->phase >= 3.1415927f) {
            stop_owned_sound(state, moby);
            moby->state = 3;
        } else {
            vec_scale_to_length((char *)offset, moby->rot_rows[2], (FastCos(state->wave_phase) + 1.0f) * 5.0f);
            FastVecAdd(moby->position, (char *)offset, state->home);
        }
        break;
    case 3:
        if (*(unsigned char *)(parent + 0x20) != 2) {
            VoicePoolRow *entry = VOICE_ROW(state->sound);

            if ((char *)entry->voice.moby != moby || !entry->voice.state)
                state->sound = PlayMobySound(0, 4, moby);
            moby->state = 4;
        } else {
            stop_owned_sound(state, moby);
        }
        break;
    case 4:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 6.0f) {
            state->phase += 0.031415932f;
            state->wave_phase = FastAddRotations(state->wave_phase, 0.031415932f);
            if (state->phase >= 6.2831855f) {
                stop_owned_sound(state, moby);
                moby->state = 1;
                state->wave_phase = 3.1415927f;
                state->phase = 0;
                qcopy(moby->position, state->home);
            } else {
                vec_scale_to_length((char *)offset, moby->rot_rows[2], (FastCos(state->wave_phase) + 1.0f) * 5.0f);
                FastVecAdd(moby->position, (char *)offset, state->home);
            }
        }
        break;
    }
}
