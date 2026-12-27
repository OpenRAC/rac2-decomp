#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/world_quad.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"


extern int g_level_frame_count_l16 MACRO_ADDR;
extern u16 *g_moby_group_lists_l16[];
extern Moby *g_moby_pool_start_l16[] __attribute__((sda));
extern int g_moby_group_count_l16 __attribute__((sda));
extern int g_render_quad_color_a __attribute__((sda));
extern int g_render_quad_texture_a __attribute__((sda));
extern float g_render_quad_uv_table[8] __attribute__((sda));
extern float g_render_quad_matrix_a[16] __attribute__((sda));
extern float g_render_quad_matrix_b[16] __attribute__((sda));
extern int g_render_quad_color_b[] __attribute__((sda));
extern int g_render_quad_texture_b[] __attribute__((sda));
extern int g_render_quad_attr_a[] __attribute__((sda));
extern int g_render_quad_attr_b[] __attribute__((sda));

/* Draws alternating rotated packet pairs for the visible members of the object group. */
/* Draws alternating rotated packet pairs for the visible members of the object group. */
void DrawRotatingGroupInstances(Moby *object)
{
    float matrices[32][16], rotation[16], localRotation[12], sphere[4];
    WorldQuad packets[2];
    float angles[4], projected[4], combined[12];
    u16 *list;
    Moby *other;
    float phase;
    int count = 0, pass, pair, i, j, k;
    *(VecQuad *)sphere = 0;
    sphere[0] = 30.0f;
    sphere[3] = 1.0f;
    *(VecQuad *)projected = 0;
    phase = IntToFloat(g_level_frame_count_l16 % 1200) * PER_SEC_SQ(3);
    projected[2] = (phase + phase) * PI - PI;
    vec_copy(angles, projected);
    euler_to_matrix(rotation, angles);
    list = g_moby_group_lists_l16[object->group];
    while (object->group != 255 && object->group <= g_moby_group_count_l16 && list &&
            ((list && (s16)list[-1] >= 0) || list == g_moby_group_lists_l16[object->group])) {
        other = &g_moby_pool_start_l16[0][*list & 0x7FFF];
        if (!other)
            break;
        if (other->state == 1) {
            float *matrix = matrices[count];
            copy_matrix_rotation(matrix, other->rot_rows);
            qcopy(matrix + 12, other->position);
            matrix[15] = 1.0f;
            transform_vector(projected, sphere, matrix);
            projected[3] = 30.0f;
            if (fast_bsphere_check(projected, 512.0f) != -1) {
                multiply_matrix(matrix, matrix, rotation);
                {
                    float scale = other->scale / (((float *)other->pclass))[9];
                    scale_matrix_rows(matrix, matrix, scale);
                }
                qcopy(matrix + 12, other->position);
                matrix[15] = 1.0f;
                count++;
            }
        }
        list++;
    }
    FillQuadPacket(packets, g_render_quad_color_a, g_render_quad_texture_a, g_render_quad_uv_table, g_render_quad_matrix_a, 1);
    FillQuadPacket(&packets[1], g_render_quad_color_b[0], g_render_quad_texture_b[0], g_render_quad_uv_table, g_render_quad_matrix_b, 1);
    *(int *)(((unsigned char *)&packets[0].colors[0]) + 12) = g_render_quad_attr_a[0];
    *(int *)(((unsigned char *)&packets[1].colors[0]) + 12) = g_render_quad_attr_b[0];
    *(int *)(((unsigned char *)&packets[0].colors[0]) + 4) = g_render_quad_attr_a[0];
    *(int *)(((unsigned char *)&packets[1].colors[0]) + 4) = g_render_quad_attr_b[0];
    vec_clear_128((VecQuad *)angles);
    angles[2] = 0.3926991f;
    euler_rotation_basis(localRotation, angles);
    for (k = 0; k < 2; k++) {
        matrix_mul_vec3(packets[k].corners[2], packets[k].corners[2], localRotation);
        matrix_mul_vec3(packets[k].corners[3], packets[k].corners[3], localRotation);
    }
    multiply_matrix3x3(combined, localRotation, localRotation);
    for (pass = 0; pass < 16; pass++) {
        pair = (pass & 1) ? 2 : 0;
        for (i = 0; i < 2; i++) {
            matrix_mul_vec3(packets[i].corners[pair], packets[i].corners[pair], combined);
            matrix_mul_vec3(packets[i].corners[pair + 1], packets[i].corners[pair + 1], combined);
            if (count > 0) {
                float (*matrix)[16] = matrices;
                j = count;
                do {
                    draw_world_quad(&packets[i], matrix++, 1);
                } while (--j);
            }
        }
    }
}
