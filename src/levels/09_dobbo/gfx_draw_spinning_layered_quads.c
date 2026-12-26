#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x380];
    /* 0x380 */ f32 angle;
} DobboGfxDrawVars;

/* gfx_draw_spinning_layered_quads: the RAC1 counterpart is draw_blarg_heavy_interceptor_spinning_beam
   (rac1-decomp, src/overlays/l14_oltanis/heavy_interceptor_and_turrets.c). Its corner table is a
   complete four-vector, 64-byte object read through $gp, hence this unit's -G64 -Wa,-G64. */


extern float g_quad_l09_corner_table[4][4] __attribute__((sda)); /* quad corners */
extern char g_camera_l09_position[]; /* camera position */

extern u64 GetEffectTextureDescriptor(int);
extern float FastCos(float), FastSin(float);
extern float fast_arc_tan(float, float), vec_length_xy(void *), FastAddRotations(float, float);
extern void FastVecSub(void *, void *, void *), euler_rotation_basis(void *, void *);
extern void FastVecScale(void *, void *, float), transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *), draw_world_quad(void *, void *, int);
extern void VU1_addGSregister(int, u64);

/* Draws sixteen pairs of camera-facing quads offset along the object's spin direction, each pair
   larger and more transparent than the last, then advances the spin angle. */
void gfx_draw_spinning_layered_quads(Moby *moby) {
    DobboGfxDrawVars *pvars = moby->pvars;
    float joint_frame[4][4];    /* as in RAC1, only rows 0 and 3 are used: the frame keeps rows 1 and 2 */
    WorldQuad quad;
    float camera_mat[4][4];
    float spin_offset[4];
    float spin_dir[4];
    float to_camera[4];
    float rot[4];
    float camera_basis[3][4];
    float angle;
    float quad_size;
    float offset_distance;
    int red, green, blue, alpha;
    u32 color;
    int i, j;

    moby_transform_joint_to_world(moby, 8, joint_frame[3]);
    joint_frame[3][3] = 1.0f;
    angle = pvars->angle;
    joint_frame[0][0] = FastCos(angle);
    joint_frame[0][1] = FastSin(angle);
    joint_frame[0][2] = 0.0f;
    quad.tex0 = GetEffectTex(0xB);
    quad.tex1 = 0x0000FF9000000260ULL;
    quad.alpha = 0x8000000048ULL;
    quad.clamp = 0;
    qcopy(spin_dir, joint_frame[0]);
    qcopy(camera_mat[3], joint_frame[3]);
    camera_mat[3][3] = 1.0f;
    FastVecSub(to_camera, g_camera_l09_position, camera_mat[3]);
    rot[2] = fast_arc_tan(to_camera[0], to_camera[1]);
    rot[1] = -fast_arc_tan(vec_length_xy(to_camera), to_camera[2]);
    rot[0] = 0.0f;
    euler_rotation_basis(camera_basis, rot);
    qcopy(camera_mat[0], camera_basis[0]);
    qcopy(camera_mat[1], camera_basis[1]);
    qcopy(camera_mat[2], camera_basis[2]);
    quad.uv[0][0] = 1.0f;
    quad.uv[0][1] = 1.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 0.0f;
    quad.uv[3][1] = 0.0f;
    red = 127;
    green = 100;
    blue = 70;
    alpha = 90;
    VU1_addGSregister(0x47, 0x51001);
    quad_size = 0.1f;
    offset_distance = 0.025f;
    for (i = 0; i < 16; i++) {
        /* red is or-ed in last, after the other three (RAC1 writes one expression) */
        color = (alpha << 24) | (blue << 16) | (green << 8);
        color |= red;
        quad.colors[3] = color;
        quad.colors[2] = color;
        quad.colors[1] = color;
        quad.colors[0] = color;
        FastVecScale(spin_offset, spin_dir, offset_distance);
        for (j = 0; j < 4; j++) {
            FastVecScale(quad.corners[j], g_quad_l09_corner_table[j], quad_size);
            transform_vector(quad.corners[j], quad.corners[j], camera_mat);
            FastVecAdd(quad.corners[j], quad.corners[j], spin_offset);
        }
        draw_world_quad(&quad, 0, 0);
        FastVecScale(spin_offset, spin_dir, offset_distance * -2.0f);
        for (j = 0; j < 4; j++)
            FastVecAdd(quad.corners[j], quad.corners[j], spin_offset);
        draw_world_quad(&quad, 0, 0);
        green -= 16;
        blue -= 16;
        alpha -= 8;
        quad_size += 0.2f;
        offset_distance += 0.25f;
        if (red < 0)
            red = 0;
        if (green < 0)
            green = 0;
        if (blue < 0)
            blue = 0;
        if (alpha < 0)
            alpha = 0;
    }
    pvars->angle = FastAddRotations(pvars->angle, -0.06981318f);
}

/* Per-moby state of the beam emitter, reached through the moby's +0x68 pointer. */
typedef struct {
    char pad000[0x340];
    float glow_dir[4];
    char pad350[0x20];
    float glow_pos[4];
    float spin_angle;
    char pad384[0x422 - 0x384];
    short damaged;
} DobboBeamState;

/* Draws the camera-facing glow quad at the beam's tip, tinted red while the emitter is damaged
   (the RAC1 counterpart is draw_blarg_heavy_interceptor_camera_facing_glow). */
void beam_draw_tip_glow(Moby *moby)
{
    float mat[3][4];
    float pos[4];
    float offset[4];
    WorldQuad quad;
    float to_camera[4];
    float rot[4];
    DobboBeamState *state = moby->pvars;
    int i;

    qcopy(pos, state->glow_pos);
    pos[3] = 1.0f;
    FastVecScale(offset, state->glow_dir, 0.5f);
    FastVecAdd(pos, pos, offset);
    quad.tex0 = GetEffectTextureDescriptor(11);
    quad.tex1 = 0x0000FF9000000260ULL;
    quad.alpha = 0x8000000048ULL;
    quad.clamp = 0;
    VU1_addGSregister(0x47, 0x51001);
    FastVecSub(to_camera, g_camera_l09_position, pos);
    rot[2] = fast_arc_tan(to_camera[0], to_camera[1]);
    rot[1] = -fast_arc_tan(vec_length_xy(to_camera), to_camera[2]);
    rot[0] = 0.0f;
    euler_rotation_basis(mat, rot);
    quad.uv[0][0] = 1.0f;
    quad.uv[0][1] = 1.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 0.0f;
    quad.uv[3][1] = 0.0f;
    quad.uv[2][0] = 1.0f;
    if (state->damaged != 0) {
        quad.colors[3] = 0x7F40407F;
        quad.colors[2] = 0x7F40407F;
        quad.colors[1] = 0x7F40407F;
        quad.colors[0] = 0x7F40407F;
    } else {
        quad.colors[3] = 0x7F7F7F7F;
        quad.colors[2] = 0x7F7F7F7F;
        quad.colors[1] = 0x7F7F7F7F;
        quad.colors[0] = 0x7F7F7F7F;
    }
    for (i = 0; i < 4; i++) {
        FastVecScale(quad.corners[i], g_quad_l09_corner_table[i], 0.75f);
        transform_vector(quad.corners[i], quad.corners[i], mat);
    }
    draw_world_quad(&quad, 0, 0);
}
