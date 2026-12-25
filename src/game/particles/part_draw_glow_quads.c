#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"

typedef struct {
    f32 offset[3]; /* from the moby, turned with it */
    f32 size;
} GlowSpot;

typedef struct {
    f32 v[4];
} Corner;

typedef struct {
    f32 u, v;
} TexCoord;

#define EQUIPMENT_GLOW_VARIANT 4 /* a bit number of g_equipment_bits: which of the two lists is used (assumed) */
#define GLOW_COLOR 0x2058B0 /* orange */

extern u32 g_equipment_bits MACRO_ADDR;
extern s32 g_glow_quad_counts[2] __attribute__((sda));
extern GlowSpot *g_glow_quad_tables[2] __attribute__((sda));
extern Corner corner_template[4] SDATA(D_001AC050);
/* KEPT: retail reads the u of this table through $gp and the v by its address, so it has two declarations. */
extern TexCoord uv_gp[4] SDATA(D_001ABFF0);
extern TexCoord uv_absolute[] __asm__("D_001ABFF0") MACRO_ADDR;

extern unsigned long GetEffectTextureDescriptor(int texture);
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);
extern void draw_world_quad(void *quad, int matrix, int unk_mode);

/* Draws a list of flickering glows on a moby. How bright and big they are comes from the moby. */
void part_draw_glow_quads(Moby *moby)
{
    WorldQuad quad;
    f32 position[4];
    GlowSpot *spots;
    int count;
    int i, j;
    u32 rgb;
    int variant = (g_equipment_bits >> EQUIPMENT_GLOW_VARIANT) & 1;

    spots = g_glow_quad_tables[variant];
    count = g_glow_quad_counts[variant];
    quad.tex0 = GetEffectTextureDescriptor(5);
    quad.tex1 = TEX1_SMOOTH;
    quad.alpha = ALPHA_ADDS;
    quad.clamp = 0;
    {
        /* KEPT: byte pointers, because retail counts u and v up on their own. */
        const u8 *v_source = (const u8 *)uv_absolute;
        u8 *v_out = (u8 *)&quad + 0x54; /* quad.uv[0][1] */
        u8 *u_out = (u8 *)&quad + 0x50; /* quad.uv[0][0] */
        const u8 *u_source = (const u8 *)uv_gp;
        int k;

        for (k = 0; k < 4; k++) {
            *(f32 *)u_out = *(const f32 *)(u_source + k * 8);
            *(f32 *)v_out = *(const f32 *)(v_source + k * 8 + 4);
            u_out += 8;
            v_out += 8;
        }
    }
    /* The sphere is kept in 1/1024 of a unit. */
    FastVecScale(position, moby->bsphere, 0.0009765625f);
    for (i = 0; i < count; i++) {
        int alpha = moby->unk_BC;
        u32 color;
        float scale;

        /* How much the brightness flickers. */
        if (moby->glow_flicker) {
            alpha += math_random_int_below(moby->glow_flicker);
        }
        rgb = GLOW_COLOR;
        scale = IntToFloat(alpha) * 0.025f * spots[i].size;
        color = ((u32)alpha << 24) | rgb;
        for (j = 0; j < 4; j++) {
            quad.colors[j] = color;
            FastVecScale(quad.corners[j], &corner_template[j], scale);
            FastVecAdd(quad.corners[j], quad.corners[j], &spots[i]);
            matrix_mul_vec3(quad.corners[j], quad.corners[j], moby->rot_rows);
            FastVecAdd(quad.corners[j], quad.corners[j], position);
        }
        draw_world_quad(&quad, 0, 0);
    }
}
