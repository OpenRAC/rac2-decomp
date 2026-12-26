#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

/* func_L16_004165B0 is defined in L16_004165B0-fx-g8.c. */

extern void func_002E74B8(char *, char *, char *);
extern void func_002E7788(char *, char *, f32);
extern void func_003E9FF0(char *, char *, char *, f32);
extern int func_00357288(s32, s32, char *);
extern f32 func_002E73F8(f32);
extern f32 func_00313F98(f32, f32);
extern f32 func_00313F38(f32, f32);
extern void func_002D4CC8(char *, s32, s32, s32, char *, char *, char *, s32, f32, f32);
extern void func_003140C0(char *, f32, f32);
extern char g_turret_debris_vectors[];

/* func_L16_00416EC8 uses its dedicated quadword-copy and G16 profile. */

/* func_L16_00416FB0 is defined in L16_004165B0-aim-g8.c. */

/* func_L16_00417210 is defined in L16_00417210-g8.c. */

/* the model index the object's data block points at */
s32 turret_get_model_index_pal(char *moby) {
    char *vars = *(char **)(moby + 0x68);
    return *(s32 *)(vars + 0x60);
}

/* func_L16_00417798 is defined in L16_00417798-g8.c. */

/* func_L16_00417990 is defined in L16_00417990-g8.c. */

/* func_L16_00417DB0 is defined in L16_00417DB0.c. */



/* func_L16_004189A0 is defined in L16_004189A0.c. */

/* func_L16_00418E38 is defined in L16_004165B0-blend-g8.c. */

/* func_L16_00419140 is defined in L16_00419140-g8.c. */


extern char g_hero_state[];
extern void func_00315728(char *, char *, s32, char *, f32);
extern void func_00315948(char *, char *);

extern f32 FastAddRotations(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern s32 fast_dec_float_timer(char *);
extern void gfx_submit_subobject_angle_scale(char *);
extern void moby_set_state(char *, s32, s32);


/* func_L16_0041C990 is defined in L16_0041C990-g8.c. */


/* func_L16_0041CF80 is defined in L16_0041CF80.c. */

/* func_L16_0041E370 lives in L16_0041E370.c. */


/* func_L16_0041ECF8 lives in L16_004165B0-g8.c (it takes the address of a $gp global). */

/* func_L16_0041EE90 is defined in L16_0041EE90-g8.c. */

extern void func_002E74B8(char *, char *, char *);
extern s32 func_00313EE0(s32, s32);
extern s32 func_00313EA0(s32);
extern s32 func_003320E0(char *, char *, u32, u32, f32, u32, u32);
extern s32 func_002E8648(f32);

/* func_L16_0041F1F0 lives in L16_0041F1F0.c. */

/* func_L16_0041F360 is defined in L16_0041F360-g8.c. */

/* func_L16_0041F360 is defined in L16_004165B0-ring-g8.c. */


