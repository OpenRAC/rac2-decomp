#include "common.h"
#include "pvars/tether.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern Moby *g_moby_pool_start_l02;
extern char g_tether_local_offset[] SDATA(D_L02_001B0BC0);
extern float g_ribbon_uv_scroll_l02 __attribute__((sda));
extern float g_tether_ribbon_scroll_speed __attribute__((sda));
extern int g_tether_ribbon_alpha_core __attribute__((sda));
extern int g_tether_ribbon_alpha_halo __attribute__((sda));
extern int g_ribbon_halo_color_l02 __attribute__((sda));
extern int g_tether_ribbon_color_rgb __attribute__((sda));
extern float g_ribbon_normal_scale_l02 __attribute__((sda));
extern float g_tether_ribbon_param_a __attribute__((sda));
extern float g_tether_ribbon_width_scale_b __attribute__((sda));
extern float g_tether_ribbon_param_b __attribute__((sda));
extern float g_tether_ribbon_end_param_a __attribute__((sda));
extern float g_tether_ribbon_end_param_b __attribute__((sda));
extern char g_tether_strand_points[];
extern void tether_reset_strands(void *);
extern void tether_animate_strands(void *);
extern void gfx_draw_ribbon_with_halo_l02(float, void *, float, int, float, int, int);

/* Draws the two strips, mirrors their points across the actor's local Y axis, and draws them
   again. The floats and integers of gfx_draw_ribbon_with_halo_l02 travel in separate register banks, so the
   interleaved declaration keeps its real interface (points a0, colours a1/a2, count a3,
   f12-f14). Each pass tests its count before computing the next side: combine folds the known
   i = 0 into that test, which leaves i without a constant note, so global allocation sees its
   real live length and gives it $s1 ahead of the hoisted actor + 0x10. */
void DrawMirroredRibbons(Moby *actor) {
    TetherVars *state = actor->pvars;
    Moby *record = &g_moby_pool_start_l02[*(int *)state];
    float inverse[16];
    int color0, color1;
    int side, nextSide;
    state->unk_4C = record;
    matrix_mul_vec3(state->start, &g_tether_local_offset, actor->rot_rows);
    FastVecAdd(state->start, state->start, actor->position);
    qcopy(state->end, record->position);
    g_ribbon_uv_scroll_l02 -= g_tether_ribbon_scroll_speed;
    if (g_ribbon_uv_scroll_l02 <= -8.0f) g_ribbon_uv_scroll_l02 += 8.0f;
    color0 = (g_tether_ribbon_alpha_core << 24) | g_ribbon_halo_color_l02;
    color1 = (g_tether_ribbon_alpha_halo << 24) | g_tether_ribbon_color_rgb;
    tether_reset_strands(actor);
    tether_animate_strands(actor);
    gfx_draw_ribbon_with_halo_l02(g_ribbon_normal_scale_l02, g_tether_strand_points, g_tether_ribbon_param_a, color0, g_tether_ribbon_end_param_a, color1, state->unk_50);
    gfx_draw_ribbon_with_halo_l02(g_tether_ribbon_width_scale_b, g_tether_strand_points + 0x140, g_tether_ribbon_param_b, color0, g_tether_ribbon_end_param_b, color1, state->unk_50);
    matrix_from_basis_rows(inverse, actor->rot_rows);
    for (side = 0; side < 2; side = nextSide) {
        int i = 0;
        int more = i < state->unk_50;
        nextSide = side + 1;
        if (more) do {
            char *point = g_tether_strand_points + side * 0x140 + i*16;
            FastVecSub(point, point, actor->position);
            matrix_mul_vec3(point, point, inverse);
            *(float *)(point + 4) = -*(float *)(point + 4);
            matrix_mul_vec3(point, point, actor->rot_rows);
            FastVecAdd(point, point, actor->position);
        } while (++i < state->unk_50);
    }
    gfx_draw_ribbon_with_halo_l02(g_ribbon_normal_scale_l02, g_tether_strand_points, g_tether_ribbon_param_a, color0, g_tether_ribbon_end_param_a, color1, state->unk_50);
    gfx_draw_ribbon_with_halo_l02(g_tether_ribbon_width_scale_b, g_tether_strand_points + 0x140, g_tether_ribbon_param_b, color0, g_tether_ribbon_end_param_b, color1, state->unk_50);
    for (side = 0; side < 2; side = nextSide) {
        int i = 0;
        int more = i < state->unk_50;
        nextSide = side + 1;
        if (more) do {
            char *point = g_tether_strand_points + side * 0x140 + i*16;
            FastVecSub(point, point, actor->position);
            matrix_mul_vec3(point, point, inverse);
            *(float *)(point + 4) = -*(float *)(point + 4);
            matrix_mul_vec3(point, point, actor->rot_rows);
            FastVecAdd(point, point, actor->position);
        } while (++i < state->unk_50);
    }
}
