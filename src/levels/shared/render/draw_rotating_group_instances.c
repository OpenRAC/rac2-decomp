#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    float vertices[4][4];
    u8 attributes[0x50];
} L16DrawPacket;

extern int g_frame_l16_counter MACRO_ADDR;
extern u16 *g_group_l16_id_lists[];
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern int g_group_id_limit __attribute__((sda));
extern int g_render_quad_color_a __attribute__((sda));
extern int g_render_quad_texture_a __attribute__((sda));
extern float g_render_quad_uv_table[8] __attribute__((sda));
extern float g_render_quad_matrix_a[16] __attribute__((sda));
extern float g_render_quad_matrix_b[16] __attribute__((sda));
extern int g_render_quad_color_b[] __attribute__((sda));
extern int g_render_quad_texture_b[] __attribute__((sda));
extern int g_render_quad_attr_a[] __attribute__((sda));
extern int g_render_quad_attr_b[] __attribute__((sda));
extern float IntToFloat(int);
extern void euler_to_matrix(void *, void *);
extern void copy_matrix_rotation(void *, void *);
extern void transform_vector(void *, void *, void *);
extern int fast_bsphere_check(void *, float);
extern void multiply_matrix(void *, void *, void *);
extern void func_L03_002EFB60(void *, void *, float);
extern void FillQuadPacket(void *, int, int, void *, void *, int);
extern void vec_clear_128(VecQuad *);
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);

/* Draws alternating rotated packet pairs for the visible members of the object group. */
/* Draws alternating rotated packet pairs for the visible members of the object group. */
void DrawRotatingGroupInstances(Moby *object)
{
    float matrices[32][16], rotation[16], localRotation[12], sphere[4];
    L16DrawPacket packets[2];
    float angles[4], projected[4], combined[12];
    u16 *list;
    Moby *other;
    float phase;
    int count = 0, pass, pair, i, j, k;
    *(VecQuad *)sphere = 0;
    sphere[0] = 30.0f;
    sphere[3] = 1.0f;
    *(VecQuad *)projected = 0;
    phase = IntToFloat(g_frame_l16_counter % 1200) * 0.00083333335f;
    projected[2] = (phase + phase) * 3.1415927f - 3.1415927f;
    *(VecQuad *)angles = *(VecQuad *)projected;
    euler_to_matrix(rotation, angles);
    list = g_group_l16_id_lists[(object->group)];
    while ((object->group) != 255 && (object->group) <= g_group_id_limit && list &&
            ((list && (s16)list[-1] >= 0) || list == g_group_l16_id_lists[(object->group)])) {
        other = g_moby_instance_table[0] + ((*list & 0x7FFF) << 8);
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
                    func_L03_002EFB60(matrix, matrix, scale);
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
    *(int *)(packets[0].attributes + 12) = g_render_quad_attr_a[0];
    *(int *)(packets[1].attributes + 12) = g_render_quad_attr_b[0];
    *(int *)(packets[0].attributes + 4) = g_render_quad_attr_a[0];
    *(int *)(packets[1].attributes + 4) = g_render_quad_attr_b[0];
    vec_clear_128((VecQuad *)angles);
    angles[2] = 0.3926991f;
    euler_rotation_basis(localRotation, angles);
    for (k = 0; k < 2; k++) {
        matrix_mul_vec3(packets[k].vertices[2], packets[k].vertices[2], localRotation);
        matrix_mul_vec3(packets[k].vertices[3], packets[k].vertices[3], localRotation);
    }
    multiply_matrix3x3(combined, localRotation, localRotation);
    for (pass = 0; pass < 16; pass++) {
        pair = (pass & 1) ? 2 : 0;
        for (i = 0; i < 2; i++) {
            matrix_mul_vec3(packets[i].vertices[pair], packets[i].vertices[pair], combined);
            matrix_mul_vec3(packets[i].vertices[pair + 1], packets[i].vertices[pair + 1], combined);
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
