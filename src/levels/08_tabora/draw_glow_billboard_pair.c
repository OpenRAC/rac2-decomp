#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
/* DrawGlowBillboardPair needs -G64: the 64-byte corner template is addressed through $gp. */
#include "structs/hero.h"
#include "structs/gs_packet.h"

extern f32 g_slot_positions[][16];
extern CameraSystem g_camera_l08;
/* sda on the incomplete array keeps its address one unsplit `la` (lui+addiu at the use). */
extern f32 g_beam_end_positions[][4] __attribute__((sda));
extern f32 g_beam_l08_corner_table[4][4] __attribute__((sda));


/* Draws a glowing sparkle at each end of a beam slot. */
void DrawGlowBillboardPair(s32 unused, s32 index)
{
    struct {
        f32 vertices[4][4];
        s32 colors[4];
        f32 uv[8];
        s64 primitive, texture, blend, tag;
    } packet;
    f32 basis[3][4], position[4], jitter[4];
    f32 size;

    qcopy(position, g_slot_positions[index]);
    position[3] = 1.0f;
    FastVecSub(basis[0], g_camera_l08.pos, position);
    vec_scale_to_length(basis[0], basis[0], 1.0f);
    FastVecCross(basis[1], basis[0], g_hero.gravity_dir);
    vec_scale_to_length(basis[1], basis[1], -1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);

    packet.texture = GetEffectTextureDescriptor(11);
    packet.tag = 0xFF00000044LL;
    packet.blend = GS_TEX1_SMOOTH;
    packet.primitive = 5;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = -1;
    packet.uv[0] = 0;
    packet.uv[1] = 0;
    packet.uv[2] = 0;
    packet.uv[3] = 1;
    packet.uv[4] = 1;
    packet.uv[5] = 0;
    packet.uv[6] = 1;
    packet.uv[7] = 1;

    size = math_random_float_range(0.3f, 0.325f);
    if (!level_is_resident_flag_clear()) size = 0.3125f;
    jitter[0] = math_random_signed_float_range(0, 0.05f);
    jitter[1] = math_random_signed_float_range(0, 0.05f);
    jitter[2] = math_random_signed_float_range(0, 0.05f);
    if (!level_is_resident_flag_clear()) jitter[2] = jitter[1] = jitter[0] = 0.025f;

    {
        s32 corner;
        f32 (*p)[4];
        f32 (*out)[4];
        for (corner = 0; corner < 4; corner++) {
            out = &packet.vertices[corner];
            p = &g_beam_l08_corner_table[corner];
            FastVecScale(out, p, size);
            transform_vector(out, out, basis[0]);
            FastVecAdd(out, out, jitter);
        }
    }
    draw_world_quad(packet.vertices, 0, 0);

    packet.tag = 0xFF00000048LL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = 0x60FF10FF;
    {
        s32 corner;
        f32 (*p)[4];
        f32 (*out)[4];
        for (corner = 0; corner < 4; corner++) {
            out = &packet.vertices[corner];
            p = &g_beam_l08_corner_table[corner];
            FastVecScale(out, p, size * 3.0f);
            transform_vector(out, out, basis[0]);
        }
    }
    draw_world_quad(packet.vertices, 0, 0);

    qcopy(position, g_beam_end_positions[index]);
    FastVecSub(basis[0], g_camera_l08.pos, position);
    vec_scale_to_length(basis[0], basis[0], 1.0f);
    FastVecCross(basis[1], basis[0], g_hero.gravity_dir);
    vec_scale_to_length(basis[1], basis[1], -1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);

    size = math_random_float_range(0.2f, 0.225f);
    if (!level_is_resident_flag_clear()) size = 0.2225f;
    packet.tag = 0xFF00000044LL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = -1;
    {
        s32 corner;
        f32 (*p)[4];
        f32 (*out)[4];
        for (corner = 0; corner < 4; corner++) {
            out = &packet.vertices[corner];
            p = &g_beam_l08_corner_table[corner];
            FastVecScale(out, p, size);
            transform_vector(out, out, basis[0]);
            FastVecAdd(out, out, jitter);
        }
    }
    draw_world_quad(packet.vertices, 0, 0);

    packet.tag = 0xFF00000048LL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = 0x60FF10FF;
    {
        s32 corner;
        f32 (*p)[4];
        f32 (*out)[4];
        for (corner = 0; corner < 4; corner++) {
            out = &packet.vertices[corner];
            p = &g_beam_l08_corner_table[corner];
            FastVecScale(out, p, size * 3.0f);
            transform_vector(out, out, basis[0]);
        }
    }
    draw_world_quad(packet.vertices, 0, 0);
}
