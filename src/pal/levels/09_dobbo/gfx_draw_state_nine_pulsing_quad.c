#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"
#include "enums/level.h"
#include "globals/glow_context.h"

extern int g_current_map_index[3] __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l09;
extern float g_glow_rotation __attribute__((sda));
extern float g_glow_quad_matrix[4][4] MACRO_ADDR;

/* Draws the pulsing quad that marks the object while the level is src state 9: its corners are
   rotated about Z, moved to the object and queued with a sine-modulated alpha. */
void gfx_draw_state_nine_pulsing_quad_pal(char *moby)
{
    float mat[3][4];
    float rot[4];
    float corners[4][4];
    float offset[4];
    float *dest, *src, *first;
    int i, id, phase;
    unsigned int color;

    if (g_current_map_index[0] != LEVEL_DOBBO)
        return;

    id = -1;
    if ((unsigned int)(g_scene_playback_state_l09.frame - 2) <= 998)
        id = 0x47;
    if (id == -1)
        return;

    qzero_nc(rot);
    rot[2] = g_glow_rotation;
    euler_rotation_basis(mat, rot);
    vec_scale_to_length(offset, mat, 0.05f);
    first = corners[0];
    dest = first;
    src = g_glow_quad_matrix[0];
    for (i = 3; i >= 0; --i) {
        matrix_mul_vec3(dest, src, mat);
        src -= 4;
        FastVecAdd(dest, dest, moby + 0x10);
        FastVecAdd(dest, dest, offset);
        dest += 4;
    }

    phase = g_scene_playback_state_l09.frame % 100;
    {
        float denom = IntToFloat(100);
        float angle = (float)phase * DEG(360);
        angle /= denom;
        color = FloatToInt((FastSin(angle) * 0.5f + 0.5f) * 48.0f);
    }
    color = ((color + 80) << 24) | 0x808080;
    DrawQuadWithRotatedUVs(first, id, 0, color, 0);
}
