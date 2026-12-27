#include "common.h"
#include "structs/moby.h"
#include "pvars/banner.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/enemies.h"

/* Every 60th frame draws two new table indices into the state; then combines each table vector with the object matrix and stores the two results in the state. */

extern s32 g_level_frame_count_l18;

extern u8 g_emitter_offset_vectors[];

/* Every 60th frame picks two new random entries (0 to 5) of the offset table. Every frame it
   transforms both offsets by the moby's matrix, adds the moby's position, stores the points at
   pvars+0x10 and pvars+0xB0, and updates the spinning parts. */
void banner_move_ribbon_ends(Moby *moby) {
    BannerVars *pvars;
    u8 *moby_pos;
    u8 *moby_matrix;
    VecQuad point;
    s32 i;
    s32 frame = g_level_frame_count_l18;
    s32 frame_in_cycle = frame % 60;

    pvars = moby->pvars;
    if (frame_in_cycle) {
        /* the level's frame counter has not reached its turn yet */
    } else {
        pvars->end_points[0] = math_random_int_below(6);
        pvars->end_points[1] = math_random_int_below(6);
    }
    moby_pos = moby->position;
    moby_matrix = moby->rot_rows;
    i = pvars->end_points[0];
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(VecQuad *)pvars->ribbons[0].end = point;
    i = pvars->end_points[1];
    matrix_mul_vec3(&point, g_emitter_offset_vectors + i * 16, moby_matrix);
    FastVecAdd(&point, moby_pos, &point);
    *(VecQuad *)pvars->ribbons[1].end = point;
    banner_swing_ribbons(moby);
}
