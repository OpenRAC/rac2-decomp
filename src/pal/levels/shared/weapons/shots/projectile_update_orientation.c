#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "pvars/projectile4.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Projectile2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 angle;
} Projectile2Vars;

extern char g_projectile_draw_callback[];

/* rebuilds the object's orientation matrix from its stored angles and hands it to the stage */
void projectile_update_orientation_pal(Moby *object)
{
    Projectile4Vars *vars = object->pvars;
    float matrix[4];
    char *position = object->position;
    char *basis = &vars->unk_10;

    vec_scale_to_length(matrix, vars->velocity, 1.0f);
    math_build_axis_angle_quat(matrix, matrix, vars->angle);
    FastVecScale(basis, vars, vars->blast_radius);
    vec_rotate_by_quaternion(basis, basis, matrix);
    vars->unk_20[0] = -vars->unk_10;
    vars->unk_20[1] = -vars->unk_14;
    vars->unk_20[2] = -vars->unk_18;
    FastVecAdd(basis, position, basis);
    FastVecAdd(vars->unk_20, position, vars->unk_20);
    vars->angle = fast_subtract_rotations(vars->angle, PAL_SPEED(DEG(18)));
    gfx_add_draw_callback_first(g_projectile_draw_callback, object);
}
