#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorReviveVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3A];
    /* 0x60 */ s16 unk_60;
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65;
    /* 0x66 */ u8 unk_66;
    /* 0x67 */ u8 pad_67[0x13];
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x1D];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 pad_9A[0x450];
    /* 0x4EA */ u16 unk_4EA;
    /* 0x4EC */ u8 pad_4EC[0x4];
    /* 0x4F0 */ u16 unk_4F0;
} MaktarActorReviveVars;

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorTearVars {
    /* 0x00 */ u8 pad_00[0x2E];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x4B];
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x435];
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ u8 pad_4B4[0x36];
    /* 0x4EA */ s16 unk_4EA;
} MaktarActorTearVars;

extern void moby_set_state(char *, int, int);
extern void moby_set_state();
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void set_moby_color(void *, u8, u8, u8);
extern u8 g_actor_match_key;

/* Sets the actor up: re-registers its sub-objects and arms its effects. */
void actor_revive_pal(Moby *moby, int wave_threshold) {
    MaktarActorReviveVars *state = moby->pvars;
    int i;

    state->unk_20 = (float)state->unk_24;
    state->unk_98 = 0;
    moby_set_controller_speed_limits((u8 *)moby, 0.0064000003f, 0.16000001f,
                  0.0016755164f, 0.12566373f);
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    state->unk_7A = 0;
    moby->in_view = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    {
        char **slot = (char **)((char *)state + 0x4C0);

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                *(u16 *)(*slot + 0x34) &= 0xFFFE;
                *(u8 *)(*slot + 0x31) = 1;
                *(int *)(*slot + 0x98) = *(int *)(*(int *)(*slot + 0x24) + 0x10);
            }
            slot++;
        }
    }
    {
        short flag = state->unk_60;

        state->unk_4F0 = wave_threshold;
        state->unk_4EA = 0;
        if (flag != 0) {
            state->unk_60 = 0;
            set_moby_color(moby, state->unk_64, state->unk_65,
                          state->unk_66);
            state->unk_62 = 1;
        }
    }
}


extern void actor_tear_down(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void vec_random_direction(char *, float, float);
extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);
extern void FastVecAdd(void *, void *, void *);
extern void IncrementMaktarTypeCounter(int, int);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);

/* Tears the actor down: stops its effect, clears its sub-objects, resets flags. */
void actor_tear_down_pal(Moby *moby) {
    MaktarActorTearVars *state = moby->pvars;
    char buffer[0x10];
    int i;

    if (state->unk_4EA == 1)
        IncrementMaktarTypeCounter((int)moby->parent, 0xB22);
    state->unk_4EA = 0;
    state->unk_4B0 = 0;
    state->unk_7A = 0;
    state->unk_2E = 1;
    if (moby->in_view != 0) {
        SpawnExplosion_pal(moby->position, 0, 0x1E, 5, 5, 5, 0x2D, 1, 0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
        vec_random_direction(buffer, 0.040000003f, 0.10000001f);
        FastVecAdd(buffer, buffer, (char *)state + 0xE0);
        part_spawn_masked_debris_pal(moby, 0x7F, buffer, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    {
        char **slot = (char **)((char *)state + 0x4C0);

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                *(unsigned short *)(*slot + 0x34) |= 1;
                *(unsigned char *)(*slot + 0x31) = 0;
                *(int *)(*slot + 0x98) = 0;
            }
            slot++;
        }
    }
    anim_start_blended_pal(moby, 0, 0, 3);
    func_PAL_002A0F68(moby);
    moby_set_state(moby, 1, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags =
        (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

