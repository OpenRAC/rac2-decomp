#include "common.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "globals/hero_moby_default.h"

/* g_nGameState (symbol_addrs): read once through $gp, once by its absolute address. */
extern int g_current_game_mode;
extern int g_current_game_mode_gp SDATA(D_001A8BB0);
extern HeroMobyDefault g_hero_moby_default;
/* Two GP-addressed tables: a 32-byte block copied into the packet, and four row vectors. */
extern char g_ground_shadow_header[32] SDATA(D_001ABF90);
extern char g_ground_shadow_matrix[64] SDATA(D_001ABFB0);

typedef struct {
    float v[4];
} Vector;


extern int bsphere_check_alpha(void *, int *, float);

/* Draws a soft shadow square on the ground under an object, fading it with distance and during the end-of-level fade. */
void gfx_draw_ground_shadow(Moby *object)
{
    float projected[4];
    WorldQuad packet;
    float pos[4];
    int alpha;
    int i;
    float height;
    char *point;

    alpha = 0;
    scale_vector(projected, object, 0.0009765625f);
    if (bsphere_check_alpha(projected, &alpha, 32.0f) < 0)
        return;
    if (g_current_game_mode_gp == GAME_MODE_SPACE && g_hero_moby_default.mode == 1 && g_hero_moby_default.frame >= 151) {
        alpha -= (g_hero_moby_default.frame - 150) * 4;
        if (alpha <= 0)
            return;
    }
    packet.tex0 = GetEffectTextureDescriptor(0);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    packet.clamp = GS_CLAMP_REPEAT;
    FastMemCopy((packet.uv[0]), g_ground_shadow_header, 32);
    FastVecScale(pos, object, 0.0009765625f);
    height = object->position[2] + 0.1f;
    if (g_current_game_mode == GAME_MODE_SPACE || g_current_game_mode == GAME_MODE_PLAY)
        height = coll_probe_ground_height_below(object->position, 0, 0.5f) + 0.1f;
    point = object->position;
    for (i = 0; i < 4; i++) {
        Vector *row;

        packet.colors[i] = ((alpha >> 1) << 24) | 0x808080;
        row = (Vector *)packet.corners[i];
        matrix_mul_vec3(row, g_ground_shadow_matrix + 16 * i, object->rot_rows);
        FastVecAdd(row, row, point);
        row->v[2] = height;
    }
    draw_world_quad(((Vector *)packet.corners[0]), 0, 0);
}
