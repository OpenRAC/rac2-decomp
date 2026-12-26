#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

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

extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void moby_set_state(char *, int, int);
extern s32 part_spawn_damage_debris_pal(char *, char *, char *);
extern void set_moby_color(void *, u8, u8, u8);

/* The func_L02_003F17B0 reset for the level-11 mover: the same turn rates, its own state
   layout, and the path follower (func_PAL_002B3F18) restarted in place of the two child
   slots. */
void path_mover_reset_pal(Moby *moby, int path_index) {
    PathMoverResetVars *vars = moby->pvars;

    vars->unk_20 = (float)vars->unk_24;
    vars->unk_256 = 0;
    vars->unk_88 = 0;
    moby_set_controller_speed_limits((u8 *)moby, 0.0064000003f, 0.16000001f,
                  0.0016755164f, 0.12566373f);
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    vars->unk_6A = 0;
    vars->unk_2E = 1;
    moby->in_view = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    vars->path_index = path_index;
    vars->unk_200 = 0;
    part_spawn_damage_debris_pal(moby, vars->unk_1F0, &vars->unk_20);
    if (vars->unk_50 != 0) {
        vars->unk_50 = 0;
        set_moby_color(moby, vars->unk_54, vars->unk_55,
                      vars->unk_56);
        vars->unk_52 = 1;
    }
}

