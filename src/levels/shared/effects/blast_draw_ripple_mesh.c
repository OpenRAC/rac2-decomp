#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BlastVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale_x;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 brightness;
} BlastVars;

typedef float RippleVector[4] __attribute__((aligned(16)));
typedef struct {
    RippleVector vertices[4];
    int colors[4];
    float uv[4][2];
    unsigned long gs[4];
} RippleQuad;
extern int g_blast_ripple_alpha_a __attribute__((sda));
extern int g_blast_ripple_alpha_b __attribute__((sda));
extern int g_blast_ripple_alpha_c __attribute__((sda));
extern int g_blast_ripple_alpha_d __attribute__((sda));
extern int g_blast_ripple_alpha_fix __attribute__((sda));
extern int g_blast_ripple_texture_index __attribute__((sda));
extern int g_blast_ripple_base_color __attribute__((sda));
extern float g_blast_ripple_scale __attribute__((sda));
extern float g_blast_uv_scroll_v __attribute__((sda));
extern char *g_blast_effect_records __attribute__((sda));
extern int *g_blast_l00_ripple_particles MACRO_ADDR;
extern short g_blast_ripple_quad_indices[][4][2];
extern RippleVector g_blast_ripple_vertices[];
extern float g_blast_ripple_uvs[][2];
extern RippleVector g_camera_l00_position;
extern unsigned long GetEffectTextureDescriptor(int);
extern void vec_clear_128(void *);
extern void FastVecScale(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float vec_length_xy(void *);
extern float math_ease_out_quad(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern char *AllocateOwnedEffectParticle(char *, int, float, float, void *);
extern void draw_world_quad(void *, int, int);
/* func_L00_003E6030 builds and submits the 143 quads listed in D_L00_0029A090: each corner is
   scaled, pushed along its own z by a ripple, moved to OBJECT and summed for the quad's centre. A
   quad whose normal has a positive dot product with (centre - D_L00_001B8DC0) keeps an effect in
   its table entry, placed at that centre, and is passed to func_00280B90.

   The locals are declared together at the top, the counter and the two pointers last: gcc numbers
   a pseudo at its declaration, and PRE's reaching registers take their stack slots in the order of
   the hash of the base register, so these declarations decide the order of the spill slots. */
/* Draws the rippling inner blast shell as 143 quads and starts a spark effect on each quad that faces the camera. */
void blast_draw_ripple_mesh(Moby *object)
{
    RippleQuad quad;
    RippleVector matrix[3];
    RippleVector normal, center, saved_center, edge1, edge2;
    unsigned long tex_reg, alpha_a, alpha_b, alpha_c, alpha_d, alpha_fix, alpha, frame_reg;
    int tex_index, base_colour, colour, brightness;
    float scale_x, scale_y;
    int vertex_index, uv_index;
    float scroll, u, base_v, v;
    float length, height, clamped, amount, swell, ripple, lift;
    float px, py, pz;
    float facing;
    int i;
    char *self = object;
    int index = 0;
    BlastVars *vars = object->pvars;
    tex_index = g_blast_ripple_texture_index;
    tex_reg = GetEffectTextureDescriptor(tex_index);
    quad.gs[1] = tex_reg;
    alpha_a = g_blast_ripple_alpha_a;
    alpha_b = g_blast_ripple_alpha_b;
    alpha_c = g_blast_ripple_alpha_c;
    alpha_d = g_blast_ripple_alpha_d;
    alpha_fix = g_blast_ripple_alpha_fix;
    alpha = alpha_a | (alpha_b << 2);
    alpha |= alpha_c << 4;
    alpha |= alpha_d << 6;
    alpha |= alpha_fix << 32;
    quad.gs[3] = alpha;
    frame_reg = 0xFF9000000260UL;
    quad.gs[2] = frame_reg;
    quad.gs[0] = 0;
    vec_clear_128(matrix[0]);
    vec_clear_128(matrix[1]);
    vec_clear_128(matrix[2]);
    scale_x = vars->scale_x * 0.0625f + 1.0f;
    matrix[0][0] = scale_x;
    scale_y = vars->scale_x * 0.0625f + 1.0f;
    matrix[1][1] = scale_y;
    matrix[2][2] = 1.0f;
    brightness = vars->brightness << 24;
    base_colour = g_blast_ripple_base_color;
    colour = base_colour + brightness;
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = colour;
    do {
        Moby *moby = self;
        for (i = 0; i < 4; i++) {
            vertex_index = g_blast_ripple_quad_indices[index][i][0];
            uv_index = g_blast_ripple_quad_indices[index][i][1];
            FastVecScale(quad.vertices[i], g_blast_ripple_vertices[vertex_index], g_blast_ripple_scale);
            u = g_blast_ripple_uvs[uv_index][0];
            quad.uv[i][0] = u;
            base_v = g_blast_ripple_uvs[uv_index][1];
            scroll = g_blast_uv_scroll_v;
            v = base_v - scroll;
            quad.uv[i][1] = v;
        }
        vec_clear_128(center);
        for (i = 0; i < 4; i++) {
            matrix_mul_vec3(quad.vertices[i], quad.vertices[i], matrix);
            length = vec_length_xy(quad.vertices[i]);
            height = 1.5f - length * (2.0f / 3.0f);
            clamped = height > 0.0f ? height : 0.0f;
            amount = clamped * (2.0f / 3.0f);
            swell = math_ease_out_quad(amount);
            ripple = vars->scale_x * 1.5f;
            swell *= ripple;
            swell *= 0.00825f;
            quad.vertices[i][2] += swell;
            lift = vars->scale_x * 0.15f;
            quad.vertices[i][2] += lift;
            matrix_mul_vec3(quad.vertices[i], quad.vertices[i], moby->rot_rows);
            px = moby->position[0];
            quad.vertices[i][0] += px;
            py = moby->position[1];
            quad.vertices[i][1] += py;
            pz = moby->position[2];
            quad.vertices[i][2] += pz;
            FastVecAdd(center, center, quad.vertices[i]);
        }
        FastVecScale(center, center, 0.25f);
        qcopy(saved_center, center);
        FastVecSub(normal, center, g_camera_l00_position);
        vec_scale_to_length(normal, normal, 1.0f);
        FastVecSub(edge1, quad.vertices[2], quad.vertices[0]);
        FastVecSub(edge2, quad.vertices[2], quad.vertices[1]);
        FastVecCross(center, edge1, edge2);
        vec_scale_to_length(center, center, 1.0f);
        facing = FastVecDot(normal, center);
        if (facing > 0.0f) {
            if (g_blast_l00_ripple_particles[index] == 0) {
                if (moby->state != 6)
                    g_blast_l00_ripple_particles[index] = AllocateOwnedEffectParticle(g_blast_effect_records, 1, 0.0f, 0.0f, saved_center);
            } else if (*(int *)(g_blast_l00_ripple_particles[index] + 124) == 0) {
                if (moby->state != 6)
                    g_blast_l00_ripple_particles[index] = AllocateOwnedEffectParticle(g_blast_effect_records, 1, 0.0f, 0.0f, saved_center);
                else
                    g_blast_l00_ripple_particles[index] = 0;
            }
            if (g_blast_l00_ripple_particles[index])
                qcopy((void *)g_blast_l00_ripple_particles[index], saved_center);
            draw_world_quad(&quad, 0, 0);
        }
    } while (++index < 143);
}
