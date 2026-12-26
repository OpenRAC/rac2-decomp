#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/moby.h"
/* SweepAndDrawRibbonRing: own -G8 unit (default game profile by name). */

extern f32 g_ribbon_inner_uv_start __attribute__((sda));
extern u32 g_ribbon_l16_inner_color __attribute__((sda));
extern s32 g_ribbon_l16_param_a __attribute__((sda));
extern u32 g_ribbon_l16_outer_color[] MACRO_ADDR;
extern s32 g_ribbon_l16_param_b[] MACRO_ADDR;
extern f32 g_ribbon_inner_uv_end[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_start[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_end[] MACRO_ADDR;
extern char g_particle_template[] MACRO_ADDR;

/* Constructs and clips the expanding ring, then draws its two surfaces. */
