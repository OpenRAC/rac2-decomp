#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "pvars/lava_gun.h"
#include "structs/world_quad.h"

/* The trail drawn behind an object: three textured layers along the 35-entry
 * position ring at g_lava_gun_ring_entries. */

/* A strip packet handed to draw_world_quad. */
/* A ring entry is 64 bytes; only its first position is used here. */
typedef struct {
    Vec4 position, other;
    char pad[32];
} TrailPoint;

/* The ring bookkeeping at object +0x68. */
typedef struct {
    Vec4 position;
    char pad[0x34];
    int count;
    int index;
    char pad4C[12];
    float u, v;
} TrailState;

extern TrailPoint *g_lava_gun_ring_entries __attribute__((sda));
extern Vec4 g_camera_l00_position;

/* Not the same function in every level. */
extern void ref_L00_0041B1B8_00(void *packet);

/* Draw the three layers. The outer layer is six times wider, and both widths
 * taper by 0.94 per segment. */
/* Draws a glowing three-layer trail behind an object, following its recent positions. */
void DrawPositionRingTrail(Moby *self, float width)
{
    WorldQuad core, streak, glow;
    /* transform_vector consumes all four consecutive columns. */
    Vec4 basis[4], narrowOffset, wideOffset, first, second;
    LavaGunVars *state = self->pvars;
    int index, next;
    float half;

    if (state->ring_count == 0) {
        return;
    }

    core.tex0 = GetEffectTextureDescriptor(10);
    core.tex1 = 0xFF9000000260LL;
    core.alpha = 0x4000000064LL;
    core.colors[0] = core.colors[1] = core.colors[2] = core.colors[3] = 0x609F9F9F;
    core.clamp = GS_CLAMP_REPEAT;

    streak.tex0 = GetEffectTextureDescriptor(14);
    streak.tex1 = 0xFF9000000260LL;
    streak.alpha = 0x4000000068LL;
    streak.colors[0] = streak.colors[1] = streak.colors[2] = streak.colors[3] = 0x507F7F7F;
    streak.clamp = GS_CLAMP_REPEAT;

    glow.tex0 = GetEffectTextureDescriptor(43);
    glow.tex1 = 0xFF9000000260LL;
    glow.alpha = 0x5000000068LL;
    glow.clamp = GS_CLAMP_REPEAT;
    glow.colors[0] = glow.colors[1] = glow.colors[2] = glow.colors[3] = 0x55103080;

    half = width * 0.5f;
    narrowOffset.q = 0;
    narrowOffset.f[3] = 1.0f;
    narrowOffset.f[2] = math_random_float_range(half, width);
    wideOffset.q = 0;
    wideOffset.f[3] = 1.0f;
    wideOffset.f[2] = narrowOffset.f[2] * 6.0f;
    ref_L00_0041B1B8_00(&core);

    core.uv[0][0] = state->unk_58;
    core.uv[0][1] = state->unk_5C;
    core.uv[1][0] = state->unk_58;
    core.uv[1][1] = state->unk_5C + 1.0f;
    core.uv[2][0] = state->unk_58 + 1.0f;
    core.uv[2][1] = state->unk_5C;
    core.uv[3][0] = state->unk_58 + 1.0f;
    core.uv[3][1] = state->unk_5C + 1.0f;

    streak.uv[0][0] = state->unk_58;
    streak.uv[0][1] = 0.0f;
    streak.uv[1][0] = state->unk_58;
    streak.uv[1][1] = 1.0f;
    streak.uv[2][0] = state->unk_58 + 1.0f;
    streak.uv[2][1] = 0.0f;
    streak.uv[3][0] = state->unk_58 + 1.0f;
    streak.uv[3][1] = 1.0f;

    glow.uv[0][0] = state->unk_58;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = state->unk_58;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = state->unk_58 + 1.0f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = state->unk_58 + 1.0f;
    glow.uv[3][1] = 1.0f;

    /* Basis at the trail's head. */
    qcopy_nc(&first, &state->pad_00);
    index = state->ring_head;
    qcopy_nc(&second, &g_lava_gun_ring_entries[index].position);
    FastVecSub(basis, &second, &first);
    vec_scale_to_length(basis, basis, 1.0f);
    FastVecSub(&basis[1], &g_camera_l00_position, &first);
    FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1.0f);
    FastVecCross(&basis[1], basis, &basis[2]);
    qcopy_nc(&basis[3], &first);

    *(VecQuad *)core.corners[0] = (VecQuad)narrowOffset.q;
    FastVecScale(core.corners[1], core.corners, -1.0f);
    transform_vector(core.corners, core.corners, basis);
    transform_vector(core.corners[1], core.corners[1], basis);
    *(VecQuad *)streak.corners[0] = (VecQuad)*(VecQuad *)core.corners[0];
    *(VecQuad *)streak.corners[1] = (VecQuad)*(VecQuad *)core.corners[1];

    *(VecQuad *)glow.corners[0] = (VecQuad)wideOffset.q;
    FastVecScale(glow.corners[1], glow.corners, -1.0f);
    transform_vector(glow.corners, glow.corners, basis);
    transform_vector(glow.corners[1], glow.corners[1], basis);

    {
        int i;

        for (i = 1; i < state->ring_count; i++) {
            *(VecQuad *)core.corners[2] = (VecQuad)narrowOffset.q;
            FastVecScale(core.corners[3], core.corners[2], -1.0f);
            *(VecQuad *)glow.corners[2] = (VecQuad)wideOffset.q;
            FastVecScale(glow.corners[3], glow.corners[2], -1.0f);

            next = index - 1;
            if (next < 0) {
                next = 34;
            }
            first.q = (VecQuad)g_lava_gun_ring_entries[index].position.q;
            second.q = (VecQuad)g_lava_gun_ring_entries[next].position.q;

            FastVecSub(basis, &second, &first);
            vec_scale_to_length(basis, basis, 1.0f);
            FastVecSub(&basis[1], &g_camera_l00_position, &first);
            FastVecCross(&basis[2], &basis[1], basis);
            vec_scale_to_length(&basis[2], &basis[2], 1.0f);
            FastVecCross(&basis[1], basis, &basis[2]);
            basis[3].q = (VecQuad)first.q;

            transform_vector(core.corners[2], core.corners[2], basis);
            transform_vector(core.corners[3], core.corners[3], basis);
            transform_vector(glow.corners[2], glow.corners[2], basis);
            transform_vector(glow.corners[3], glow.corners[3], basis);
            *(VecQuad *)streak.corners[2] = (VecQuad)*(VecQuad *)core.corners[2];
            *(VecQuad *)streak.corners[3] = (VecQuad)*(VecQuad *)core.corners[3];

            draw_world_quad(&core, 0, 0);
            draw_world_quad(&streak, 0, 0);
            draw_world_quad(&glow, 0, 0);

            /* Each draw may change its packet; advance each layer separately. */
            *(VecQuad *)core.corners[0] = (VecQuad)*(VecQuad *)core.corners[2];
            *(VecQuad *)core.corners[1] = (VecQuad)*(VecQuad *)core.corners[3];
            qcopy_nc(streak.corners, streak.corners[2]);
            qcopy_nc(streak.corners[1], streak.corners[3]);
            *(VecQuad *)glow.corners[0] = (VecQuad)*(VecQuad *)glow.corners[2];
            *(VecQuad *)glow.corners[1] = (VecQuad)*(VecQuad *)glow.corners[3];

            index = index - 1 < 0 ? 34 : index - 1;
            width *= 0.94f;
            half *= 0.94f;
            core.colors[0] = core.colors[1] = core.colors[2];
            streak.colors[0] = streak.colors[1] = streak.colors[2];
            glow.colors[0] = glow.colors[1] = glow.colors[2];
            narrowOffset.f[2] = math_random_float_range(half, width);
            wideOffset.f[2] = narrowOffset.f[2] * 6.0f;
        }
    }

    basis[3].q = (VecQuad)second.q;
    transform_vector(core.corners[2], core.corners[2], basis);
    transform_vector(core.corners[3], core.corners[3], basis);
}
