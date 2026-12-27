#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaRailResetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ s16 unk_72;
    /* 0x74 */ u8 pad_74[0x1DC];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 pad_254[0x2C];
    /* 0x280 */ u32 unk_280;
    /* 0x284 */ u32 unk_284;
    /* 0x288 */ u32 unk_288;
} JobaRailResetVars;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x8];
    u8 *model;
    u8 pad28[0x9];
    u8 b31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x49];
    u8 b7F;
    u8 pad80[0x18];
    u32 w98;
    u8 pad9C[0x1C];
    s32 slot;
    u8 padBC[0x4];
    u8 mtx[0x30];
    s32 rotW;
    f32 rotX;
    f32 rotZ;
} L11Moby;
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern f32 *arena_get_center_point(s32 a0);
extern f32 g_joba_orbit_radius __attribute__((sda));
extern f32 g_orbit_enemy_start_z __attribute__((sda));

/* Resets a Joba enemy to full health and its starting state, then puts it on the orbit circle
   in the arena (PAL: v1.01 joba_rail_reset). */
void joba_rail_reset_pal(Moby *moby_bytes) {
    Moby *moby = moby_bytes;
    JobaRailResetVars *vars = moby_bytes->pvars;
    f32 *rail_point;
    f32 trig;
    f32 new_y;
    u32 model_word;

    vars->unk_20 = (f32)vars->unk_24;
    model_word = moby->pclass->collision;
    moby->flags &= 0xFFFE;
    moby->in_view = 1;
    moby->collision = model_word;
    vars->unk_2E = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags & 0xFFB9) | 0x1000;
    vars->unk_60 = 0;
    part_spawn_damage_debris_pal(moby, vars->unk_50, &vars->unk_20);
    if (vars->unk_70 != 0) {
        vars->unk_70 = 0;
        set_moby_color(moby, vars->unk_280, vars->unk_284,
                      vars->unk_288);
        vars->unk_72 = 1;
    }
    moby_set_state(moby_bytes, 2, 2);
    vars->unk_250 = 0;
    trig = FastCos(vars->unk_250);
    rail_point = arena_get_center_point((s32)moby->parent);
    moby->position[0] = g_joba_orbit_radius * trig + rail_point[0];
    trig = FastSin(vars->unk_250);
    rail_point = arena_get_center_point((s32)moby->parent);
    new_y = g_joba_orbit_radius * trig + rail_point[1];
    moby->position[2] = g_orbit_enemy_start_z;
    moby->rot[1] = -DEG(90);
    *(s32 *)moby->rot = 0;
    moby->position[1] = new_y;
    moby->rot[2] = FastAddRotations(PI, vars->unk_250);
    euler_rotation_basis(moby->rot_rows[0], moby->rot);
}
