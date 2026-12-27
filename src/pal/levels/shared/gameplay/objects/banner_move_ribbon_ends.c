#include "common.h"
#include "structs/moby.h"
#include "pvars/banner.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/enemies.h"

extern s32 g_level_frame_count_l18;
extern u8 g_emitter_offset_vectors[];

/* Every 50 frames picks two new table vectors for the banner, then places both ends relative to the object (PAL: 50 frame period). */
void banner_move_ribbon_ends_pal(Moby *moby) {
    BannerVars *vars;
    u8 *moby_pos;
    u8 *moby_matrix;
    VecQuad point;
    s32 i;
    s32 frame = g_level_frame_count_l18;
    s32 frame_in_cycle = frame % 50;

    vars = moby->pvars;
    if (frame_in_cycle) {
        /* the level's frame counter has not reached its turn yet */
    } else {
        vars->end_points[0] = math_random_int_below(6);
        vars->end_points[1] = math_random_int_below(6);
    }
    moby_pos = moby->position;
    moby_matrix = moby->rot_rows;
    i = vars->end_points[0];
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(VecQuad *)vars->ribbons[0].end = point;
    i = vars->end_points[1];
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(VecQuad *)vars->ribbons[1].end = point;
    banner_swing_ribbons(moby);
}
