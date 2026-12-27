#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboTargetMarkerVars {
    /* 0x00 */ u8 pad_00[0x330];
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ u8 pad_340[0xE2];
    /* 0x422 */ s16 unk_422;
    /* 0x424 */ u8 pad_424[0x10];
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ f32 radius;
} DobboTargetMarkerVars;

typedef char PacketExtent[sizeof(WorldQuad) == 0x90 ? 1 : -1];
extern CameraSystem g_camera_l09;
/* This consumer reads four complete rows; the external owner extent stays open. */
extern float g_quad_corner_table_alt_gp[][4] SDATA(D_L09_001B1240);

/* Draws a glowing flat marker on the ground at the object's target spot, plus a flash when it was just hit. */
void target_marker_draw(Moby *object)
{
    float position[4];
    WorldQuad packet;
    float direction[4], adjusted[4];
    DobboTargetMarkerVars *state = object->pvars;
    float distance, radius, remaining;
    int i;
    qcopy(position, state->unk_330);
    position[2] += 0.01f;
    position[3] = 1.0f;
    packet.tex0 = GetEffectTextureDescriptor(11);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.clamp = GS_CLAMP_REPEAT;
    VU1_addGSregister(GS_REG_FBA, 0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    FastVecSub(direction, g_camera_l09.pos, position);
    distance = FastVecLength(direction);
    if (distance > 0.0f) {
        radius = state->radius;
        remaining = distance - 2.0f;
        if (remaining < radius) {
            radius = remaining;
            if (radius < 0.0f)
                radius = 0.0f;
        }
        vec_scale_to_length(adjusted, direction, radius);
        FastVecAdd(position, position, adjusted);
    }
    packet.uv[0][0] = 1.0f;
    packet.uv[0][1] = 1.0f;
    packet.uv[1][0] = 0.0f;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[2][1] = 0.0f;
    packet.uv[3][0] = 0.0f;
    packet.uv[3][1] = 0.0f;
    if (state->unk_422 != 0) {
        packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = 0x7F40407F;
    } else {
        packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = 0x40507F7F;
    }
    for (i = 0; i < 4; i++) {
        FastVecScale(packet.corners[i], g_quad_corner_table_alt_gp[i], state->unk_434);
        FastVecAdd(packet.corners[i], packet.corners[i], position);
    }
    draw_world_quad(&packet, 0, 0);
    if (((unsigned char *)state)[0x42B] != 0) {
        packet.tex0 = GetEffectTextureDescriptor(32);
        for (i = 0; i < 4; i++) {
            FastVecScale(packet.corners[i], g_quad_corner_table_alt_gp[i], 1.0f);
            FastVecAdd(packet.corners[i], packet.corners[i], position);
        }
        draw_world_quad(&packet, 0, 0);
        ((unsigned char *)state)[0x42B] = 0;
    }
}
