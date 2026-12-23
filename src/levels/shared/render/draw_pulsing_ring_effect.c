#include "include_asm.h"
#include "common.h"

/* func_L02_003E2150 needs -g (its two division pads) besides -G8: config/cflags.txt. */

typedef int Quadword __attribute__((mode(TI)));

/* The 144-byte quad packet func_L02_002EF968 fills (L02_002EF968-helpers.c). */
struct RingPacket {
    union {
        Quadword q;
        float f[4];
    } vertices[4];
    int colors[4];
    float uv[4][2];
    long state[4];
};

extern void copy_matrix_rotation(void *, void *);
extern void euler_rotation_basis(void *, void *);
/* (a, b, phase) with its float first: the EE passes each bank in order. */
extern u32 PulseColor(float, u32, u32);
extern void FillQuadPacket(struct RingPacket *, int, u32, float (*)[2], void *, int);
extern void gfx_transform_and_draw_entries(struct RingPacket *, int, float *, int, float *);
extern float math_fast_sin_or_cos_b(float);
extern u32 FastTweenColor(u32, u32, float);
extern void draw_world_quad(struct RingPacket *, float *, int);
extern void multiply_matrix3x3(float *, float *, float *);

/* Level data, at its level-02 addresses. */
extern u32 g_pulsing_ring_colors[] __attribute__((sda)); /* 001B0808: the two pulse colors */
extern float g_pulsing_ring_base_uvs[][2] SDATA(ref_L02_003E2150_01); /* 001B0798 */
extern char g_pulsing_ring_base_vertices[];                     /* 002985C0: two quads' vertices */
extern float g_pulsing_ring_bob_height __attribute__((sda)); /* 001B0810: height scale */
extern float g_pulsing_ring_bob_base_height __attribute__((sda)); /* 001B0814: height base */
extern int g_pulsing_ring_band_segment_count __attribute__((sda)); /* 001B07B8: ring repeat count */
extern int g_pulsing_ring_band_texture __attribute__((sda)); /* 001B07BC: ring texture */
extern float g_pulsing_ring_band_uvs[][2] SDATA(ref_L02_003E2150_07); /* 001B07C0 */
extern char g_pulsing_ring_band_vertices[] SDATA(ref_L02_003E2150_08);     /* 001B0820 */
extern int g_pulsing_ring_glow_texture __attribute__((sda)); /* 001B07E0: glow texture */
extern float g_pulsing_ring_glow_uvs[][2] SDATA(ref_L02_003E2150_10); /* 001B07E8 */
extern char g_pulsing_ring_glow_vertices[] SDATA(ref_L02_003E2150_11);     /* 001B0860 */

/* Draws a pulsing ring around the object: two quads turned 32 times, a ring of quads
   raised by a sine bob and turned ref_05 times, then three passes of two glow quads. */
void DrawPulsingRingEffect(char *obj) {
    struct RingPacket packets[3];
    float rotate[12], first[16], angles[4], second[16];
    char *data = *(char **)(obj + 0x68);
    u32 color;
    int i, j;

    copy_matrix_rotation(first, obj + 0xC0);
    qcopy(first + 12, obj + 0x10);
    *(Quadword *)angles = 0;
    first[15] = 1.0f;
    angles[2] = 0.1963495463f;
    euler_rotation_basis(rotate, angles);
    color = PulseColor(*(float *)(data + 0x18), g_pulsing_ring_colors[0], g_pulsing_ring_colors[1]);
    FillQuadPacket(&packets[0], 5, color, g_pulsing_ring_base_uvs, g_pulsing_ring_base_vertices, 1);
    FillQuadPacket(&packets[1], 5, color, g_pulsing_ring_base_uvs, g_pulsing_ring_base_vertices + 0x40, 1);
    gfx_transform_and_draw_entries(&packets[0], 2, rotate, 32, first);

    copy_matrix_rotation(second, obj + 0xC0);
    qcopy(second + 12, obj + 0x10);
    second[15] = 1.0f;
    second[14] += g_pulsing_ring_bob_base_height + g_pulsing_ring_bob_height * math_fast_sin_or_cos_b(*(float *)(data + 0x1C));
    angles[2] = 6.283185482f / g_pulsing_ring_band_segment_count;
    euler_rotation_basis(rotate, angles);
    color = PulseColor(*(float *)(data + 0x18), *(u32 *)(data + 0x28), *(u32 *)(data + 0x2C));
    color = FastTweenColor(color & 0xFFFFFF, color, *(float *)(data + 0x20));
    FillQuadPacket(&packets[0], g_pulsing_ring_band_texture, color, g_pulsing_ring_band_uvs, g_pulsing_ring_band_vertices, 1);
    gfx_transform_and_draw_entries(&packets[0], 1, rotate, g_pulsing_ring_band_segment_count, second);

    angles[2] = 2.09439516f;
    euler_rotation_basis(rotate, angles);
    FillQuadPacket(&packets[0], g_pulsing_ring_glow_texture, color, g_pulsing_ring_glow_uvs, g_pulsing_ring_glow_vertices, 1);
    FillQuadPacket(&packets[1], g_pulsing_ring_glow_texture, color, g_pulsing_ring_glow_uvs, g_pulsing_ring_glow_vertices, 1);
    for (j = 0; j < 4; j++)
        packets[1].vertices[j].f[2] += 0.1f;
    for (i = 2; i >= 0; i--) {
        draw_world_quad(&packets[0], second, 1);
        draw_world_quad(&packets[1], second, 1);
        multiply_matrix3x3(second, second, rotate);
    }
}
