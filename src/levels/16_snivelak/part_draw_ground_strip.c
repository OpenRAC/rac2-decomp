#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/gs_packet.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakPartDrawVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
} SnivelakPartDrawVars;

extern int g_ground_strip_texture_id __attribute__((sda));
extern void gfx_init_quad_packet_table(void *);
/* The record gfx_init_quad_packet_table resets: four vertices, four words, eight floats,
   then three 64-bit fields. */
typedef struct {
    struct {
        int texture_id;
        float x;
        float y;
        float z;
    } v[4];
    int p[4];
    float f[8];
    long long q;
    long long r;
    long long s;
} L16_004182A8_rec;

/* The record, a 64-bit word, a matrix, a vector and a direction. */
typedef struct {
    L16_004182A8_rec rec;
    long long t;
    float mat[12];
    float vec[4];
    float dir[4];
} frame;

/* The caller supplies an unused scale in F12; the body replaces it before use. */
/* Draws two fading, randomly tinted strips of ground effect around a hit point. */
void part_draw_ground_strip(Moby *moby, float *hit_point, float unused_scale, int base_color, int fade_a, int fade_b) {
    frame fr;
    SnivelakPartDrawVars *vars;
    long long texture_id;
    long long sv;
    long long tw;
    long long tv;

    vars = moby->pvars;

    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 5.0f)) << 24);
    gfx_init_quad_packet_table(&fr.rec);

    fr.rec.f[0] = vars->unk_10;
    fr.rec.f[1] = 0.0f;
    fr.rec.f[2] = vars->unk_10;
    fr.rec.f[3] = 1.0f;
    fr.rec.f[4] = vars->unk_10 + 1.0f;
    fr.rec.f[5] = 0.0f;
    fr.rec.f[6] = vars->unk_10 + 1.0f;
    fr.rec.f[7] = 1.0f;

    texture_id = GetEffectTextureDescriptor(g_ground_strip_texture_id);
    fr.rec.r = texture_id;
    fr.rec.s = GS_TEX1_SMOOTH;
    fr.t = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    fr.rec.p[0] = base_color + fade_a;
    fr.rec.q = 0LL;

    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[1] = base_color + fade_a;
    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[2] = base_color + fade_a;
    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[3] = base_color + fade_a;

    fr.dir[2] = moby->rot[2];
    fr.dir[1] = moby->rot[1];
    fr.dir[0] = DEG(90);
    fr.dir[3] = 0.0f;
    euler_to_matrix(fr.mat, fr.dir);

    fr.vec[0] = hit_point[0];
    fr.vec[1] = hit_point[1];
    fr.vec[2] = hit_point[2];
    fr.vec[3] = 1.0f;
    FastVecScale(fr.rec.v, fr.rec.v, 1.0f);
    FastVecScale(&fr.rec.v[1], &fr.rec.v[1], 1.0f);
    FastVecScale(&fr.rec.v[2], &fr.rec.v[2], 1.0f);
    FastVecScale(&fr.rec.v[3], &fr.rec.v[3], 1.0f);
    draw_world_quad(&fr.rec, fr.mat, 0);

    tv = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    fr.rec.f[0] = vars->unk_18;
    fr.rec.f[1] = 0.0f;
    fr.rec.f[2] = vars->unk_18;
    fr.rec.f[3] = 1.0f;
    fr.t = tv;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[0] = base_color + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[1] = base_color + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[2] = base_color + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    fr.rec.p[3] = base_color + fade_b;
    fr.rec.f[4] = vars->unk_18 + 1.0f;
    fr.rec.f[5] = 0.0f;
    fr.rec.f[6] = vars->unk_18 + 1.0f;
    fr.rec.f[7] = 1.0f;
    draw_world_quad(&fr.rec, fr.mat, 0);
}
