#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"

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
extern float g_camera_l09_position[];
/* This consumer reads four complete rows; the external owner extent stays open. */
extern float D_L09_001B1240_gp[][4] SDATA(D_L09_001B1240);
extern u64 GetEffectTextureDescriptor(int);
extern void VU1_addGSregister(unsigned int, u64);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void draw_world_quad(void *, void *, int);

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
    packet.tex1 = 0xFF9000000260ULL;
    packet.alpha = 0x8000000048ULL;
    packet.clamp = 0;
    VU1_addGSregister(0x4A, 0);
    VU1_addGSregister(0x47, 0x51001);
    FastVecSub(direction, g_camera_l09_position, position);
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
        FastVecScale(packet.corners[i], D_L09_001B1240_gp[i], state->unk_434);
        FastVecAdd(packet.corners[i], packet.corners[i], position);
    }
    draw_world_quad(&packet, 0, 0);
    if (((unsigned char *)state)[0x42B] != 0) {
        packet.tex0 = GetEffectTextureDescriptor(32);
        for (i = 0; i < 4; i++) {
            FastVecScale(packet.corners[i], D_L09_001B1240_gp[i], 1.0f);
            FastVecAdd(packet.corners[i], packet.corners[i], position);
        }
        draw_world_quad(&packet, 0, 0);
        ((unsigned char *)state)[0x42B] = 0;
    }
}
