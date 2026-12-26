#include "common.h"
#include "vector_math.h"
#include "game/render.h"
/* func_L16_0041F360: own -G8 unit (default game profile by name). */

extern f32 g_ribbon_inner_uv_start __attribute__((sda));
extern u32 g_ribbon_l16_inner_color __attribute__((sda));
extern s32 g_ribbon_l16_param_a __attribute__((sda));
extern u32 g_ribbon_l16_outer_color[] MACRO_ADDR;
extern s32 g_ribbon_l16_param_b[] MACRO_ADDR;
extern f32 g_ribbon_inner_uv_end[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_start[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_end[] MACRO_ADDR;
extern char g_particle_template[] MACRO_ADDR;
extern void make_hit_descriptor(char *, char *, s32, char *, f32);
extern s32 CollLine(char *, char *, s32, char *, char *);

/* Constructs and clips the expanding ring, then draws its two surfaces. */
