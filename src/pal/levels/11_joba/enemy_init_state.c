#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaEnemyInitVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x1F8];
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ s16 mode;
    /* 0x286 */ s16 active;
} JobaEnemyInitVars;

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void func_PAL_002A0F68(char *);
extern void set_moby_color(char *, int, int, int);
extern int moby_spawn_linked(char *, int, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void moby_set_state(void *, int, int);

/* Sets up an enemy when it appears: clears its lock, picks its look (active or resting) and starts
   its animation (PAL: 50 Hz speed limits). */
void enemy_init_state_pal(Moby *object, int mode, int active) {
    JobaEnemyInitVars *state = object->pvars;
    unsigned short flags;
    char *definition;
    int cache;

    state->unk_282 = 0;
    state->unk_88 = 0;
    state->unk_20 = state->unk_24;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f,
                  0.010053098f, 0.25132746f);
    flags = object->flags;
    definition = object->pclass;
    cache = *(int *)(definition + 0x10);
    object->flags = (flags | 0x1000) & 0xFFB9;
    object->collision = cache;
    object->unk_7F = 0;
    if (state->active != 0) {
        moby_set_state(object, 7, 3);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 1, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    state->unk_2E = 1;
    state->mode = mode;
    state->unk_6A = 0;
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(object, state->unk_54,
                      state->unk_55, state->unk_56);
        state->unk_52 = 1;
    }
}
