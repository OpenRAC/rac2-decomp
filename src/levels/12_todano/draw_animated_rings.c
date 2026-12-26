/* Three animated ring packets, rendered in twelve rotated copies. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawAnimatedRingsVars {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ f32 radius;
    /* 0x70 */ f32 phase;
} DrawAnimatedRingsVars;

typedef unsigned int u128 __attribute__((mode(TI)));
typedef union { u128 quad; float value[4]; } RingVector;
typedef struct { RingVector vertex[4]; unsigned int color[4]; float uv[4][2]; u64 tag[4]; } RingPacket;
typedef struct { RingVector column[4]; } RingMatrix;
extern void copy_matrix_rotation(RingMatrix *, void *);
extern void euler_to_matrix(RingMatrix *, RingVector *);
extern void multiply_matrix3x3(RingMatrix *, RingMatrix *, RingMatrix *);
extern void draw_world_quad(RingPacket *, RingMatrix *, int);
extern int FloatToInt(float);
extern u64 GetEffectTextureDescriptor(int);
extern float FastAddRotations(float, float), FastCos(float), FastSin(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern float g_ring_blast_max_radius __attribute__((sda));
extern unsigned int g_ring_blast_color_a __attribute__((sda)), g_ring_blast_color_b __attribute__((sda));
extern int g_ring_l12_texture_id __attribute__((sda));
extern int g_ring_gs_state_a __attribute__((sda)), g_ring_gs_state_b __attribute__((sda));
extern float g_ring_z_scale __attribute__((sda));
extern float g_ring_uv_u_table[][2] SDATA(D_L12_001B1CD0);
/* Retail walks X through $gp and Y through an absolute cursor. */
extern float g_ring_l12_uv_v_table[] NOT_SDA;
/* Draws the moby's blast ring: three thin bands, each a 30 degree segment repeated twelve times
   around the moby. The radius comes from pvars+0x6C; the fraction of the value at pvars+0x70
   animates band height and color, and the ring fades out as the radius nears its maximum. */
void DrawAnimatedRings(Moby *moby)
{
    RingPacket packets[3];
    RingMatrix ring_matrix, step_rotation;
    RingVector step_angles, start_point, end_point;
    DrawAnimatedRingsVars *pvars = moby->pvars;
    float alpha, phase, radius, start_angle, end_angle, half_height;
    int i, j, copy;
    int color;
    step_angles.quad = 0;
    step_angles.value[2] = 0.52359885f;
    copy_matrix_rotation(&ring_matrix, moby->rot_rows);
    qcopy(&ring_matrix.column[3], moby->position);
    ring_matrix.column[3].value[3] = 1.0f;
    euler_to_matrix(&step_rotation, &step_angles);
    phase = pvars->phase - (float)FloatToInt(pvars->phase);
    alpha = (g_ring_blast_max_radius - pvars->radius) * 0.5f;
    if (alpha > 1.0f) alpha = 1.0f;
    else if (alpha < 0.0f) alpha = 0.0f;
    for (i = 0; i < 3; i++) {
        packets[i].tag[1] = GetEffectTextureDescriptor(g_ring_l12_texture_id);
        packets[i].tag[2] = 0xff9000000260UL;
        packets[i].tag[0] = 5;
        packets[i].tag[3] = ((u64)g_ring_gs_state_a << 2) | ((u64)g_ring_gs_state_b << 6) | 0x8000000000UL;
        radius = pvars->radius - (float)i * 0.05f;
        start_angle = (float)i * 0.17453295f;
        end_angle = FastAddRotations(start_angle, 0.52359885f);
        start_point.value[0] = FastCos(start_angle) * radius;
        start_point.value[1] = FastSin(start_angle) * radius;
        start_point.value[2] = 0.0f; start_point.value[3] = 1.0f;
        end_point.value[0] = FastCos(end_angle) * radius;
        end_point.value[1] = FastSin(end_angle) * radius;
        end_point.value[2] = 0.0f; end_point.value[3] = 1.0f;
        half_height = phase * g_ring_z_scale;
        qcopy(&packets[i].vertex[0], &start_point);
        packets[i].vertex[0].value[2] = half_height;
        qcopy(&packets[i].vertex[1], &start_point);
        packets[i].vertex[1].value[2] = -half_height;
        qcopy(&packets[i].vertex[2], &end_point);
        packets[i].vertex[2].value[2] = half_height;
        qcopy(&packets[i].vertex[3], &end_point);
        packets[i].vertex[3].value[2] = -half_height;
        color = FastTweenColor(g_ring_blast_color_a, g_ring_blast_color_b, (1.0f - phase) * alpha);
        for (j = 0; j < 4; j++) {
            packets[i].color[j] = color;
            packets[i].uv[j][0] = g_ring_uv_u_table[j][0];
            packets[i].uv[j][1] = g_ring_l12_uv_v_table[j * 2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }
    for (copy = 11; copy >= 0; copy--) {
        multiply_matrix3x3(&ring_matrix, &ring_matrix, &step_rotation);
        draw_world_quad(&packets[0], &ring_matrix, 1);
        draw_world_quad(&packets[1], &ring_matrix, 1);
        draw_world_quad(&packets[2], &ring_matrix, 1);
    }
}
