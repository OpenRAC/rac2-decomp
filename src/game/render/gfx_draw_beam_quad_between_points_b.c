#include "include_asm.h"
#include "names.h"

typedef int TI128 __attribute__((mode(TI)));
typedef unsigned int u32;
typedef struct {
    TI128 position[4];
    u32 color[4];
    float uv[4][2];
    unsigned long primitive, texture, mode, registers;
} EffectPacket;
typedef struct {
    EffectPacket packet;
    float beam_dir[4];
    float side[4];
    float normal[4];
    TI128 origin;
    TI128 width_offset;
} Frame;

extern unsigned long GetEffectTextureDescriptor(int);
extern void ref_00322138_00(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);
extern char g_beam_quad_b_view_position[];

/* Fills an effect packet (texture 14, uv square, corners from the state block's two reference points) and draws it. */
void gfx_draw_beam_quad_between_points_b(char *moby)
{
    Frame work;
    char *pvars = *(char **)(moby + 0x68);
    char *start_point;
    char *end_point;

    work.packet.texture = GetEffectTextureDescriptor(14);
    end_point = pvars + 0x390;
    start_point = pvars + 0x380;
    work.width_offset = 0;
    work.packet.mode = 0x0000ff9000000260UL;
    work.packet.registers = 0x0000008000000048UL;
    work.packet.primitive = 0;
    work.packet.color[1] = 0x1F7F7F7F;
    work.packet.color[0] = 0x1F7F7F7F;
    work.packet.color[3] = 0x1F7F7F7F;
    ((float *)&work.width_offset)[3] = 1.0f;
    work.packet.color[2] = 0x1F7F7F7F;
    ((float *)&work.width_offset)[2] = 0.05000000074505806f;
    ref_00322138_00(&work.packet);
    work.packet.uv[0][0] = 0;
    work.packet.uv[0][1] = 0;
    work.packet.uv[1][0] = 0;
    work.packet.uv[1][1] = 1.0f;
    work.packet.uv[2][0] = 1.0f;
    work.packet.uv[2][1] = 0;
    work.packet.uv[3][0] = 1.0f;
    work.packet.uv[3][1] = 1.0f;
    FastVecSub(work.beam_dir, end_point, start_point);
    vec_scale_to_length(work.beam_dir, work.beam_dir, 1.0f);
    FastVecSub(work.side, g_beam_quad_b_view_position, start_point);
    FastVecCross(work.normal, work.side, work.beam_dir);
    vec_scale_to_length(work.normal, work.normal, 1.0f);
    FastVecCross(work.side, work.beam_dir, work.normal);
    /* The three basis vectors and this origin form the matrix that places each pair of corners
       at one end of the beam. */
    work.origin = *(TI128 *)start_point;
    work.packet.position[0] = work.width_offset;
    FastVecScale(&work.packet.position[1], &work.packet.position[0], -1.0f);
    transform_vector(&work.packet.position[0], &work.packet.position[0], work.beam_dir);
    transform_vector(&work.packet.position[1], &work.packet.position[1], work.beam_dir);
    work.origin = *(TI128 *)end_point;
    work.packet.position[2] = work.width_offset;
    FastVecScale(&work.packet.position[3], &work.packet.position[2], -1.0f);
    transform_vector(&work.packet.position[2], &work.packet.position[2], work.beam_dir);
    transform_vector(&work.packet.position[3], &work.packet.position[3], work.beam_dir);
    draw_world_quad(&work.packet, 0, 0);
}
