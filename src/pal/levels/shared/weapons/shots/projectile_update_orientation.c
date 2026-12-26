#include "common.h"
#include "structs/moby.h"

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

extern void FastVecAdd(char *first, char *second, char *third);
extern void vec_scale_to_length(char *dst, char *src, float x);
extern void math_build_axis_angle_quat(void *a, void *b, float f);
extern void FastVecScale(char *a, char *b, float f);
extern void vec_rotate_by_quaternion(char *a, char *b, char *c);
extern float fast_subtract_rotations(float a, float b);
extern void gfx_add_draw_callback_first(char *table, char *object);
extern char g_projectile_draw_callback[];

/* rebuilds the object's orientation matrix from its stored angles and hands it to the stage */
void projectile_update_orientation_pal(Moby *object)
{
    Projectile2Vars *vars = object->pvars;
    float quat[4];
    char *position = object->position;
    char *offset = &vars->unk_10;

    vec_scale_to_length((char *)quat, vars->unk_30, 1.0f);
    math_build_axis_angle_quat(quat, quat, vars->angle);
    FastVecScale(offset, vars, vars->unk_50);
    vec_rotate_by_quaternion(offset, offset, (char *)quat);
    vars->unk_20[0] = -vars->unk_10;
    vars->unk_20[1] = -vars->unk_14;
    vars->unk_20[2] = -vars->unk_18;
    FastVecAdd(offset, position, offset);
    FastVecAdd(vars->unk_20, position, vars->unk_20);
    vars->angle = fast_subtract_rotations(vars->angle, 0.37699118f);
    gfx_add_draw_callback_first(g_projectile_draw_callback, object);
}

