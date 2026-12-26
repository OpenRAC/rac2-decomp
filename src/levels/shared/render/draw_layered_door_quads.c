#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"

/* Four position vectors, colours and UV pairs, followed by GS register words. */

typedef struct {
    u8 pad[0x140];
    float position[4];
} DoorCamera;

extern WorldQuad g_effect_quad_packets_c[], g_effect_quad_packets_a[], g_effect_quad_packets_b[];
extern float g_flare_z_offset __attribute__((sda));
extern float g_flare_time_scale __attribute__((sda));
extern float g_flare_y_scale __attribute__((sda));
extern float g_flare_x_scale __attribute__((sda));
extern float g_flare_quad_size __attribute__((sda));
extern u8 *g_flare_last_moby __attribute__((sda));
extern int g_flare_quad_count __attribute__((sda));
extern int g_frame_l08_counter;
extern DoorCamera g_hero_l08_extra_state;
extern float g_normalize_length_vec[4][4] MACRO_ADDR;
extern float g_hero_position_vec[4] NOT_SDA;
extern u8 *g_moby_pointer_table[];

extern u64 GetEffectTextureDescriptor(int);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float FastSin(float);
extern void gfx_world_to_screen_unit(void *, float *, float *);
extern void draw_world_quad(void *, int, int);
extern void FastVecSub(void *, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Draws the tiled door overlay and the collected doors' layered quads.
 * Keep the diameter live before testing the camera side. The first two passes
 * retain their source position pointer between that test and sign selection.
 */
void DrawLayeredDoorQuads(Moby *moby)
{
    float view_dir[4] __attribute__((aligned(16)));
    float from_hero[4] __attribute__((aligned(16)));
    float radius = moby->scale * 8.0f / moby->pclass->scale;
    float width = radius + radius;
    float quad_z = moby->position[2] + g_flare_z_offset;
    u8 *vars = moby->pvars;
    float side_sign;
    int i, j;
    {
        int is_below = moby->position[2] < g_hero_l08_extra_state.position[2];
        side_sign = is_below ? -1.0f : 1.0f;
    }

    /* A non-zero alpha byte in the color at +0x20 turns on the scrolling tiled overlay, drawn
       tile by tile in a square around the moby. */
    if (vars[0x23]) {
        float x, y, y2, wave;
        float row = -radius, col;
        g_effect_quad_packets_c[0].corners[0][2] = g_effect_quad_packets_c[0].corners[1][2] = g_effect_quad_packets_c[0].corners[2][2] =
            g_effect_quad_packets_c[0].corners[3][2] = quad_z + side_sign * 0.1f;
        g_effect_quad_packets_c[0].tex0 = GetEffectTextureDescriptor(-1);
        g_effect_quad_packets_c[0].colors[0] = g_effect_quad_packets_c[0].colors[1] = g_effect_quad_packets_c[0].colors[2] =
            g_effect_quad_packets_c[0].colors[3] = *(u32 *)(vars + 0x20);
        wave = IntToFloat(g_frame_l08_counter) * g_flare_time_scale;
        wave = math_wrap_angle_to_pi(wave);
        wave = FastSin(wave);
        y = moby->position[1] - radius + wave * g_flare_y_scale;
        g_effect_quad_packets_c[0].corners[0][1] = y;
        g_effect_quad_packets_c[0].corners[1][1] = y;
        y2 = y + g_flare_quad_size;
        g_effect_quad_packets_c[0].corners[3][1] = y2;
        g_effect_quad_packets_c[0].corners[2][1] = y2;
        x = moby->position[0] - radius + wave * g_flare_x_scale;
        g_effect_quad_packets_c[0].corners[2][0] = g_effect_quad_packets_c[0].corners[0][0] = x;
        g_effect_quad_packets_c[0].corners[1][0] = g_effect_quad_packets_c[0].corners[3][0] = x + g_flare_quad_size;
        gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[0], ((float *)g_effect_quad_packets_c[0].uv[0]) + 2, ((float *)g_effect_quad_packets_c[0].uv[0]) + 3);
        gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[2], ((float *)g_effect_quad_packets_c[0].uv[0]) + 6, ((float *)g_effect_quad_packets_c[0].uv[0]) + 7);
        while (row < radius) {
            col = -radius;
            while (col < radius) {
                g_effect_quad_packets_c[0].uv[0][0] = g_effect_quad_packets_c[0].uv[1][0];
                g_effect_quad_packets_c[0].uv[0][1] = g_effect_quad_packets_c[0].uv[1][1];
                g_effect_quad_packets_c[0].uv[2][0] = g_effect_quad_packets_c[0].uv[3][0];
                g_effect_quad_packets_c[0].uv[2][1] = g_effect_quad_packets_c[0].uv[3][1];
                gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[1], ((float *)g_effect_quad_packets_c[0].uv[0]) + 2, ((float *)g_effect_quad_packets_c[0].uv[0]) + 3);
                gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[3], ((float *)g_effect_quad_packets_c[0].uv[0]) + 6, ((float *)g_effect_quad_packets_c[0].uv[0]) + 7);
                draw_world_quad(g_effect_quad_packets_c, 0, 1);
                qcopy(g_effect_quad_packets_c[0].corners[0], g_effect_quad_packets_c[0].corners[1]);
                qcopy(g_effect_quad_packets_c[0].corners[2], g_effect_quad_packets_c[0].corners[3]);
                g_effect_quad_packets_c[0].corners[2][0] = g_effect_quad_packets_c[0].corners[0][0] = g_effect_quad_packets_c[0].corners[1][0];
                g_effect_quad_packets_c[0].corners[1][0] = g_effect_quad_packets_c[0].corners[3][0] = g_effect_quad_packets_c[0].corners[3][0] +
                    g_flare_quad_size;
                col += g_flare_quad_size;
            }
            g_effect_quad_packets_c[0].corners[1][1] = g_effect_quad_packets_c[0].corners[0][1] = g_effect_quad_packets_c[0].corners[2][1];
            g_effect_quad_packets_c[0].corners[2][1] = g_effect_quad_packets_c[0].corners[3][1] = g_effect_quad_packets_c[0].corners[3][1] +
                g_flare_quad_size;
            g_effect_quad_packets_c[0].corners[2][0] = g_effect_quad_packets_c[0].corners[0][0] = g_effect_quad_packets_c[0].corners[0][0] - width;
            g_effect_quad_packets_c[0].corners[1][0] = g_effect_quad_packets_c[0].corners[3][0] = g_effect_quad_packets_c[0].corners[3][0] - width;
            gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[0], ((float *)g_effect_quad_packets_c[0].uv[0]) + 2, ((float *)g_effect_quad_packets_c[0].uv[0]) + 3);
            gfx_world_to_screen_unit(g_effect_quad_packets_c[0].corners[2], ((float *)g_effect_quad_packets_c[0].uv[0]) + 6, ((float *)g_effect_quad_packets_c[0].uv[0]) + 7);
            row += g_flare_quad_size;
        }
    }
    /* Only the last listed moby draws the layered quads, for every moby in the list at once. */
    if (moby != g_flare_last_moby)
        return;
    for (i = 0; i < g_flare_quad_count; i++) {
        u8 *position;
        moby = g_moby_pointer_table[i];
        radius = moby->scale * 8.0f / moby->pclass->scale;
        quad_z = moby->position[2] + g_flare_z_offset;
        vars = moby->pvars;
        {
            int is_below = moby->position[2] < g_hero_l08_extra_state.position[2];
            position = moby->position;
            side_sign = is_below ? -1.0f : 1.0f;
        }
        qcopy(g_effect_quad_packets_a[0].corners[0], position);
        g_effect_quad_packets_a[0].corners[0][2] = quad_z + side_sign * 0.06f;
        qcopy(g_effect_quad_packets_a[0].corners[1], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[2], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[3], g_effect_quad_packets_a[0].corners[0]);
        g_effect_quad_packets_a[0].colors[0] = g_effect_quad_packets_a[0].colors[1] = g_effect_quad_packets_a[0].colors[2] =
            g_effect_quad_packets_a[0].colors[3] = *(u32 *)(vars + 0x14);
        g_effect_quad_packets_a[0].corners[2][0] = g_effect_quad_packets_a[0].corners[0][0] = g_effect_quad_packets_a[0].corners[0][0] - radius;
        g_effect_quad_packets_a[0].corners[3][0] = g_effect_quad_packets_a[0].corners[1][0] = g_effect_quad_packets_a[0].corners[1][0] + radius;
        g_effect_quad_packets_a[0].corners[1][1] = g_effect_quad_packets_a[0].corners[0][1] = g_effect_quad_packets_a[0].corners[0][1] - radius;
        g_effect_quad_packets_a[0].corners[3][1] = g_effect_quad_packets_a[0].corners[2][1] = g_effect_quad_packets_a[0].corners[2][1] + radius;
        g_effect_quad_packets_a[0].tex0 = GetEffectTextureDescriptor(*(int *)(vars + 0x10) + 0x3F);
        draw_world_quad(g_effect_quad_packets_a, 0, 1);
    }
    for (i = 0; i < g_flare_quad_count; i++) {
        u8 *position;
        moby = g_moby_pointer_table[i];
        radius = moby->scale * 8.0f / moby->pclass->scale;
        quad_z = moby->position[2] + g_flare_z_offset;
        vars = moby->pvars;
        {
            int is_below = moby->position[2] < g_hero_l08_extra_state.position[2];
            position = moby->position;
            side_sign = is_below ? -1.0f : 1.0f;
        }
        qcopy(g_effect_quad_packets_a[0].corners[0], position);
        g_effect_quad_packets_a[0].corners[0][2] = quad_z + side_sign * 0.04f;
        qcopy(g_effect_quad_packets_a[0].corners[1], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[2], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[3], g_effect_quad_packets_a[0].corners[0]);
        g_effect_quad_packets_a[0].corners[2][0] = g_effect_quad_packets_a[0].corners[0][0] = g_effect_quad_packets_a[0].corners[0][0] + radius;
        g_effect_quad_packets_a[0].corners[3][0] = g_effect_quad_packets_a[0].corners[1][0] = g_effect_quad_packets_a[0].corners[1][0] - radius;
        g_effect_quad_packets_a[0].corners[1][1] = g_effect_quad_packets_a[0].corners[0][1] = g_effect_quad_packets_a[0].corners[0][1] - radius;
        g_effect_quad_packets_a[0].corners[3][1] = g_effect_quad_packets_a[0].corners[2][1] = g_effect_quad_packets_a[0].corners[2][1] + radius;
        g_effect_quad_packets_a[0].colors[0] = g_effect_quad_packets_a[0].colors[1] = g_effect_quad_packets_a[0].colors[2] =
            g_effect_quad_packets_a[0].colors[3] = *(u32 *)(vars + 0x14);
        draw_world_quad(g_effect_quad_packets_a, 0, 1);
    }
    for (i = 0; i < g_flare_quad_count; i++) {
        moby = g_moby_pointer_table[i];
        radius = moby->scale * 8.0f / moby->pclass->scale;
        quad_z = moby->position[2] + g_flare_z_offset;
        vars = moby->pvars;
        qcopy(g_effect_quad_packets_a[0].corners[0], moby->position);
        g_effect_quad_packets_a[0].corners[0][2] = quad_z;
        qcopy(g_effect_quad_packets_a[0].corners[1], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[2], g_effect_quad_packets_a[0].corners[0]);
        qcopy(g_effect_quad_packets_a[0].corners[3], g_effect_quad_packets_a[0].corners[0]);
        g_effect_quad_packets_a[0].corners[2][0] = g_effect_quad_packets_a[0].corners[0][0] = g_effect_quad_packets_a[0].corners[0][0] + radius;
        g_effect_quad_packets_a[0].corners[3][0] = g_effect_quad_packets_a[0].corners[1][0] = g_effect_quad_packets_a[0].corners[1][0] - radius;
        g_effect_quad_packets_a[0].corners[1][1] = g_effect_quad_packets_a[0].corners[0][1] = g_effect_quad_packets_a[0].corners[0][1] + radius;
        g_effect_quad_packets_a[0].corners[3][1] = g_effect_quad_packets_a[0].corners[2][1] = g_effect_quad_packets_a[0].corners[2][1] - radius;
        g_effect_quad_packets_a[0].colors[0] = g_effect_quad_packets_a[0].colors[1] = g_effect_quad_packets_a[0].colors[2] =
            g_effect_quad_packets_a[0].colors[3] = *(u32 *)(vars + 0x14);
        draw_world_quad(g_effect_quad_packets_a, 0, 1);
    }
    if (*(int *)(vars + 0x18) == -1)
        return;
    for (i = 0; i < g_flare_quad_count; i++) {
        moby = g_moby_pointer_table[i];
        radius = moby->scale * 8.0f / moby->pclass->scale;
        quad_z = moby->position[2] + g_flare_z_offset;
        qcopy(g_effect_quad_packets_b[0].corners[0], moby->position);
        g_effect_quad_packets_b[0].corners[0][2] = quad_z;
        qcopy(g_effect_quad_packets_b[0].corners[1], g_effect_quad_packets_b[0].corners[0]);
        qcopy(g_effect_quad_packets_b[0].corners[2], g_effect_quad_packets_b[0].corners[0]);
        qcopy(g_effect_quad_packets_b[0].corners[3], g_effect_quad_packets_b[0].corners[0]);
        g_effect_quad_packets_b[0].corners[2][0] = g_effect_quad_packets_b[0].corners[0][0] = g_effect_quad_packets_b[0].corners[0][0] - radius;
        g_effect_quad_packets_b[0].corners[3][0] = g_effect_quad_packets_b[0].corners[1][0] = g_effect_quad_packets_b[0].corners[1][0] + radius;
        g_effect_quad_packets_b[0].corners[1][1] = g_effect_quad_packets_b[0].corners[0][1] = g_effect_quad_packets_b[0].corners[0][1] - radius;
        g_effect_quad_packets_b[0].corners[3][1] = g_effect_quad_packets_b[0].corners[2][1] = g_effect_quad_packets_b[0].corners[2][1] + radius;
        g_effect_quad_packets_b[0].tex0 = GetEffectTextureDescriptor(*(int *)(vars + 0x18) + 0x3F);
        g_effect_quad_packets_b[0].colors[0] = g_effect_quad_packets_b[0].colors[1] = g_effect_quad_packets_b[0].colors[2] =
            g_effect_quad_packets_b[0].colors[3] = *(u32 *)(vars + 0x1C);
        for (j = 0; j < 4; j++) {
            FastVecSub(from_hero, g_effect_quad_packets_b[0].corners[j], g_hero_position_vec);
            reflect_vector(view_dir, from_hero, g_normalize_length_vec);
            vec_scale_to_length(view_dir, view_dir, 1.0f);
            g_effect_quad_packets_b[0].uv[0][j * 2] = view_dir[0];
            g_effect_quad_packets_b[0].uv[0][j * 2 + 1] = view_dir[1];
        }
        draw_world_quad(g_effect_quad_packets_b, 0, 1);
    }
}
