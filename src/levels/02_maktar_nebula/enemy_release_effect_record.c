#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarEnemyReleaseVars {
    /* 0x00 */ u8 pad_00[0x291];
    /* 0x291 */ u8 unk_291;
    /* 0x292 */ u8 unk_292;
    /* 0x293 */ u8 pad_293[0x1D];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x24];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ void *unk_2E4;
    /* 0x2E8 */ u8 pad_2E8[0xE];
    /* 0x2F6 */ s16 unk_2F6;
} MaktarEnemyReleaseVars;

/* A unit of its own so that the call to func_L02_003D1ED0 goes through its symbol: PAL has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */

typedef int TI128 __attribute__((mode(TI)));
extern void func_31E6A0(char *, int, int);
extern void func_31E3C0(char *, int, int, int);
extern void armed_enemy_release_held_object(char *, TI128 *);
extern void enemy_release_effect_record(Moby *);
extern void func_3FC1B0(char *, int);
extern void func_315348(char *, char *);
extern void func_2F1CC8(char *, int, int);
extern void func_316220(char *);

/* Rebuilds the actor's shared effect record after the sub-object has gone. */
void enemy_release_effect_record(Moby *self) {
    MaktarEnemyReleaseVars *state = self->pvars;

    if (state->unk_2E4 != 0) {
        TI128 pos = *(TI128 *)(((char *)state->unk_2E4) + 0x10);

        armed_enemy_release_held_object(self, &pos);
    }
    if (state->unk_2F6 == 1)
        func_3FC1B0(self->parent, 0x9CA);
    state->unk_2F6 = 0;
    state->unk_2E0 = 0;
    if (state->unk_291 != 0) {
        state->unk_292 = 0;
        state->unk_2B0 = state->unk_2B4 = state->unk_2B8 = 1.0f;
        func_315348(self, (char *)state + 0x290);
        func_2F1CC8((char *)state + 0x290, 0, 0x40);
    }
    func_31E3C0(self, 0, 0, 3);
    func_316220(self);
    func_31E6A0(self, 1, 0);
    self->in_view = 0;
    self->collision = 0;
    self->flags = (self->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
