#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/moby.h"

typedef struct PathMoverVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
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
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u8 pad_8A[0x166];
    /* 0x1F0 */ f32 thresholds[4];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x52];
    /* 0x256 */ u16 unk_256;
    /* 0x258 */ u16 mode;
} PathMoverVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PathMoverResetVars {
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
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u8 pad_8A[0x166];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x52];
    /* 0x256 */ u16 unk_256;
    /* 0x258 */ u16 path_index;
} PathMoverResetVars;

extern s32 part_spawn_damage_debris_pal(char *, char *, char *);

/* The actor_revive reset for the level-11 mover: the same turn rates, its own state
   layout, and the path follower (part_spawn_damage_debris_pal) restarted in place of the two child
   slots. */
void path_mover_reset_pal(Moby *moby, int mode) {
    PathMoverVars *state = moby->pvars;

    state->health = (float)state->unk_24;
    state->unk_256 = 0;
    state->unk_88 = 0;
    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    state->unk_6A = 0;
    state->unk_2E = 1;
    moby->in_view = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    state->mode = mode;
    state->unk_200 = 0;
    part_spawn_damage_debris_pal(moby, state->thresholds, &state->health);
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(moby, state->unk_54, state->unk_55,
                      state->unk_56);
        state->unk_52 = 1;
    }
}
