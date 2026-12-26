/* KEPT: built with -G8 for the $gp loads, and with -g for the two nops before the divide. */
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 bits; float f[4]; } Vector;

/* WorldQuad of structs/world_quad.h, with corners that can be copied whole. */
typedef struct {
    Vector corners[4];
    u32 colors[4];
    f32 uv[4][2];
    u64 clamp;
    u64 tex0;
    u64 tex1;
    u64 alpha;
} RibbonQuad;

typedef struct {
    float u, v;
} TexCoord;

extern float IntToFloat(int value);
extern unsigned int FastTweenColor(int from, int to, float amount);
extern u64 GetEffectTextureDescriptor(int texture);
extern void quaternion_to_matrix(void *rotation, void *out);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void draw_world_quad(void *quad, int matrix, int unk_mode);
extern int g_trail_texture_id __attribute__((sda));
extern int g_trail_flags_a __attribute__((sda));
extern int g_trail_flags_b __attribute__((sda));
/* KEPT: retail reads the u and the v of this table in two ways, so it has two declarations. */
extern TexCoord g_trail_uv_table[] __attribute__((sda));
extern TexCoord D_001A89E0_gp[] SDATA(D_001A89E0);

/* Draws the ribbon that a moving outline leaves behind it. Each quad joins a pair of the outline's points in one past
   pose to the same pair in the pose before; step_count poses are kept in a ring, the newest at newest. */
void part_draw_trail_ribbon(Vector *points, int point_count, Vector *positions, Vector *rotations, int newest,
                            int step_count, int first_color, int last_color, float first_blend)
{
    RibbonQuad quads[16]; /* one for each pair of points */
    Vector matrix[4];
    int corner, step, next_step;
    Vector *pose, *translation; /* KEPT: plain locals; as expressions they swap two stack slots. */
    int i, j, k, n, point, pose_index;
    float amount_step, amount;
    unsigned int color;

    if (step_count < 2) {
        return;
    }
    corner = 2;
    amount_step = 1.0f / IntToFloat(step_count - 1);
    amount = amount_step * first_blend;
    color = FastTweenColor(first_color, last_color, amount_step);
    pose = matrix;
    translation = &matrix[3];
    for (i = 0; i < (point_count >> 1); i++) {
        quads[i].tex0 = GetEffectTextureDescriptor(g_trail_texture_id);
        quads[i].tex1 = 0xFF9000000260UL; /* bilinear filtering */
        quads[i].clamp = 5; /* the texture does not repeat */
        quads[i].alpha = ((long)g_trail_flags_a << 2) | ((long)g_trail_flags_b << 6) | 0x8000000000UL;
        quads[i].colors[0] = color;
        quads[i].colors[1] = color;
        for (j = 0; j < 4; j++) {
            quads[i].uv[j][0] = D_001A89E0_gp[j].u;
            quads[i].uv[j][1] = g_trail_uv_table[j].v;
        }
    }
    pose_index = newest;
    quaternion_to_matrix(&rotations[pose_index], pose);
    translation->bits = positions[pose_index].bits;
    matrix[3].f[3] = 1.0f;
    for (k = 0; k < point_count; k++) {
        transform_vector(&quads[k >> 1].corners[k & 1], points + k, pose);
    }
    for (step = 1; step < step_count; step = next_step) {
        unsigned int step_color;

        pose_index = (pose_index + step_count - 1) % step_count;
        quaternion_to_matrix(&rotations[pose_index], pose);
        translation->bits = positions[pose_index].bits;
        matrix[3].f[3] = 1.0f;
        step_color = FastTweenColor(first_color, last_color, amount);
        amount += amount_step;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        next_step = step + 1;
        /* The new edge replaces the older one of the two that a quad holds. */
        for (point = 0; point < point_count; point++) {
            transform_vector(&quads[point >> 1].corners[corner + (point & 1)], points + point, pose);
            quads[point >> 1].colors[corner + (point & 1)] = step_color;
        }
        corner = (corner + 2) % 4;
        for (n = 0; n < (point_count >> 1); n++) {
            draw_world_quad(&quads[n], 0, 1);
        }
    }
}
