/* Quad layout and rendering idiom checked against current RAC1
 * draw_offset_textured_effect_quad, moby_path_and_manipulators.c at 8bbc6b38
 * (GPL-3.0). RAC2 angle/state behavior is reconstructed independently.
 * The renderer reads a complete 0x90-byte packet, so its vertices, colors,
 * UVs and four 64-bit states belong to one fully initialized C object. */
#include "common.h"
#include "enums/game_mode.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/world_quad.h"

typedef struct { Vec4A rows[4]; } RotorMatrix;
typedef struct {
    char reserved00[0x10];
    Vec4A position, direction;
} RotorStatePrefix;
extern int g_game_l00_mode MACRO_ADDR;
extern int g_frame_l00_counter MACRO_ADDR;
/* Four measured Euler lanes; both externally owned views remain unbounded.
 * Retail writes X and passes the full vector through GP, Y/Z/W absolutely. */
extern Vec4A g_spinning_quad_rotors[] MACRO_ADDR;
extern Vec4A g_spinning_quad_rotors_gp[] SDATA(D_L00_001AF7C0) __attribute__((sda));

/* Draws two flat spinning pictures at the object, one for each side. */
void gfx_draw_spinning_quad_pair(Moby *object)
{
    WorldQuad quad;
    RotorMatrix model, phaseMatrix;
    Vec4A angles;
    RotorStatePrefix *state = object->pvars;
    int i;
    float one, minus;
    if (g_game_l00_mode == GAME_MODE_CUTSCENE)
        return;
    minus = -1.0f;
    one = 1.0f;
    for (i = 0; i < 2; i++) {
        int side = i & 1;
        float phase;
        unsigned long texture;
        float radius = square_root(state->direction.x * state->direction.x +
                                    state->direction.z * state->direction.z);
        angles.x = FastAddRotations(-fast_arc_tan(radius, state->direction.y), 1.5707963705062866f);
        angles.y = fast_arc_tan(state->direction.z, state->direction.x);
        angles.z = 0.0f;
        angles.w = 0.0f;
        g_spinning_quad_rotors_gp[0].x = 0.0f;
        phase = FastNormalizeAngle(IntToFloat(g_frame_l00_counter % 180) * 0.03490659f);
        if (side)
            phase = -phase;
        g_spinning_quad_rotors[0].y = phase;
        g_spinning_quad_rotors[0].z = 0.0f;
        g_spinning_quad_rotors[0].w = 0.0f;
        euler_to_matrix(&phaseMatrix, &g_spinning_quad_rotors_gp[0]);
        euler_to_matrix(&model, &angles);
        multiply_matrix(&model, &model, &phaseMatrix);
        qcopy(&model.rows[3], &state->position);
        quad.colors[0] = 0x80808080U;
        quad.colors[1] = 0x80808080U;
        quad.colors[2] = 0x80808080U;
        quad.colors[3] = 0x80808080U;
        texture = GetEffectTextureDescriptor(side ? 18 : 17);
        quad.tex1 = 0xFF9000000260UL;
        quad.tex0 = texture;
        quad.alpha = 0x8000000048UL;
        quad.clamp = GS_CLAMP_REPEAT;
        quad.corners[0][0] = minus; quad.corners[0][1] = 0.0f;
        quad.corners[0][2] = one; quad.corners[0][3] = one;
        quad.corners[1][0] = one; quad.corners[1][1] = 0.0f;
        quad.corners[1][2] = one; quad.corners[1][3] = one;
        quad.corners[2][0] = minus; quad.corners[2][1] = 0.0f;
        quad.corners[2][2] = minus; quad.corners[2][3] = one;
        quad.corners[3][0] = one; quad.corners[3][1] = 0.0f;
        quad.corners[3][2] = minus; quad.corners[3][3] = one;
        quad.uv[0][0] = 0.0f; quad.uv[0][1] = one;
        quad.uv[1][0] = one; quad.uv[1][1] = one;
        quad.uv[2][0] = 0.0f; quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = one; quad.uv[3][1] = 0.0f;
        draw_world_quad(&quad, &model, 1);
    }
}
