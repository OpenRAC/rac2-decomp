#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlidingPartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 sound;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 unk_20[4];
} SlidingPartVars;

extern char g_sound_state[];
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
        char *entry = g_sound_state + slot * 0x70;

        if (*(char **)(entry + 0x88) == moby && *(unsigned char *)(entry + 0x74))
            snd_stop_voice(slot);
    }
    state->sound = -1;
}
extern void snd_stop_voice(int a);
extern char g_sound_state[];
extern int PlayMobySound(int index, int a1, char *a2);

/* Five-stage mover driven by the parent's state byte: when the parent reaches 2 it starts its
   sound and moves out along its +0xE0 direction over half a turn (pi/120 a frame); when the
   parent leaves 2 it does the same back, only while g_hero.motion.pos is more than 6 away, and at a
   full turn returns to its saved position and waits again. */
void sliding_part_update_pal(Moby *moby)
{
    SlidingPartVars *state = moby->pvars;
    char *parent = (char *)(g_moby_l11_table + (state->unk_08 << 8));
    float offset[4];

    switch (moby->state) {
    case 0:
        moby->state = 1;
        state->unk_0C = 3.1415927f;
        state->unk_10 = 0;
        qcopy(state->unk_20, moby->position);
        moby->flags |= 0x800;
    case 1:
        if (*(unsigned char *)(parent + 0x20) == 2) {
            char *entry = g_sound_state + state->sound * 0x70;

            if (*(char **)(entry + 0x88) != moby || !*(unsigned char *)(entry + 0x74))
                state->sound = PlayMobySound(0, 4, moby);
            moby->state = 2;
            state->unk_0C = 3.1415927f;
            state->unk_10 = 0;
        } else {
            stop_owned_sound(state, moby);
        }
        break;
    case 2:
        state->unk_10 += 0.031415932f;
        state->unk_0C = FastAddRotations(state->unk_0C, 0.031415932f);
        if (state->unk_10 >= 3.1415927f) {
            stop_owned_sound(state, moby);
            moby->state = 3;
        } else {
            vec_scale_to_length((char *)offset, moby->rot_rows[2], (FastCos(state->unk_0C) + 1.0f) * 5.0f);
            FastVecAdd(moby->position, (char *)offset, state->unk_20);
        }
        break;
    case 3:
        if (*(unsigned char *)(parent + 0x20) != 2) {
            char *entry = g_sound_state + state->sound * 0x70;

            if (*(char **)(entry + 0x88) != moby || !*(unsigned char *)(entry + 0x74))
                state->sound = PlayMobySound(0, 4, moby);
            moby->state = 4;
        } else {
            stop_owned_sound(state, moby);
        }
        break;
    case 4:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 6.0f) {
            state->unk_10 += 0.031415932f;
            state->unk_0C = FastAddRotations(state->unk_0C, 0.031415932f);
            if (state->unk_10 >= 6.2831855f) {
                stop_owned_sound(state, moby);
                moby->state = 1;
                state->unk_0C = 3.1415927f;
                state->unk_10 = 0;
                qcopy(moby->position, state->unk_20);
            } else {
                vec_scale_to_length((char *)offset, moby->rot_rows[2], (FastCos(state->unk_0C) + 1.0f) * 5.0f);
                FastVecAdd(moby->position, (char *)offset, state->unk_20);
            }
        }
        break;
    }
}
