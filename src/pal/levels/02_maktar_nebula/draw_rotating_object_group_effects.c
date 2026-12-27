/* DrawRotatingObjectGroupEffects_pal, the PAL copy of DrawRotatingObjectGroupEffects: the same C. */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/world_quad.h"
extern int g_level_frame_count_l02;
extern Moby *g_moby_pool_start_l02;
extern unsigned short *g_moby_group_lists_l02[];
extern int g_quad_packet_texture_ids[] __attribute__((sda)), g_quad_packet_colors[] __attribute__((sda));
extern int g_quad_packet_texture_ids_gp SDATA(D_L02_001B0A68), g_quad_packet_colors_gp SDATA(D_L02_001B0A98);
extern float g_quad_packet_uv_pairs[][2] SDATA(D_L02_001B0A78);
extern float g_quad_packet_extents[][4] MACRO_ADDR;
extern float g_quad_packet_extents_gp[][4] SDATA(D_L02_001B0AB0);
extern float g_quad_packet_extents_alt_gp[][4] SDATA(D_L02_001B0AF0);
extern int g_quad_packet_texture_id_l02 __attribute__((sda));
extern unsigned int g_quad_packet_color_pair[] SDATA(D_L02_001B0B38);
extern float g_quad_packet_extent_step __attribute__((sda));
extern float g_quad_packet_uv_table[][2] MACRO_ADDR;
extern float g_quad_packet_uv_table_gp[][2] SDATA(D_L02_001B0B48);
extern CameraSystem g_camera_l02;

/* Draws the actor's object group as rotating quads, then a mirrored quad and three effects per
 * visible object. Each bound of the first vertex loop is built in two steps beside its test:
 * loop.c moves such a pair out of the loop after the copy of offsetAddress, while a single load
 * would stay ahead of that copy. */
void DrawRotatingObjectGroupEffects_pal(Moby *actor) {
    float matrices[32][16] __attribute__((aligned(16)));
    float rotation[16] __attribute__((aligned(16)));
    unsigned int visible[32];
    float tilt[12] __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    WorldQuad packet[2];
    float angles[4] __attribute__((aligned(16))), point[4] __attribute__((aligned(16)));
    float doubled[12] __attribute__((aligned(16))), identity[16] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16))), offset[4] __attribute__((aligned(16)));
    unsigned short *entry;
    unsigned short id;
    float frame;
    int count = 0, i = 0, layer, pass, nextLayer, nextPass;
    int uvIndex;
    int draw;
    float *offsetAddress;
    unsigned int color;
    *(VecQuad *)probe = 0;
    probe[0] = 30.0f;
    probe[3] = 1.0f;
    *(VecQuad *)point = 0;
    frame = IntToFloat(g_level_frame_count_l02 % 500);
    point[0] = (frame * PER_SEC_SQ(6) + frame * PER_SEC_SQ(6)) * PI - PI;
    vec_copy(angles, point);
    euler_to_matrix(rotation, angles);
    entry = g_moby_group_lists_l02[actor->group];
    while (count < 32) {
        Moby *object;
        id = *entry;
        object = &g_moby_pool_start_l02[id & 0x7FFF];
        visible[count] = (object->parts_left >> 15) ^ 1;
        moby_transform_joint_point(object, 0, matrices[count]);
        transform_vector(point, probe, matrices[count]);
        point[3] = 30.0f;
        if (fast_bsphere_check(point, 512.0f) != -1) {
            multiply_matrix(matrices[count], matrices[count], rotation);
            count++;
        }
        if ((short)*entry++ < 0) break;
    }
    FillQuadPacket(packet, g_quad_packet_texture_ids_gp, g_quad_packet_colors_gp, g_quad_packet_uv_pairs, g_quad_packet_extents_gp, 1);
    FillQuadPacket(packet + 1, g_quad_packet_texture_ids[1], g_quad_packet_colors[2], g_quad_packet_uv_pairs, g_quad_packet_extents_alt_gp, 1);
    packet[0].colors[1] = packet[0].colors[3] = g_quad_packet_colors[1];
    packet[1].colors[1] = packet[1].colors[3] = g_quad_packet_colors[3];
    vec_clear_128(angles);
    angles[0] = 0.3926991f;
    euler_rotation_basis(tilt, angles);
    for (i = 0; i < 2; i++) {
        matrix_mul_vec3(packet[i].corners[2], packet[i].corners[2], tilt);
        matrix_mul_vec3(packet[i].corners[3], packet[i].corners[3], tilt);
    }
    multiply_matrix3x3(doubled, tilt, tilt);
    for (pass = 0; pass < 16; pass = nextPass) {
        int pair = (pass & 1) ? 2 : 0;
        nextPass = pass + 1;
        for (layer = 0; layer < 1; layer = nextLayer) {
            nextLayer = layer + 1;
            matrix_mul_vec3(packet[layer].corners[pair], packet[layer].corners[pair], doubled);
            matrix_mul_vec3(packet[layer].corners[pair + 1], packet[layer].corners[pair + 1], doubled);
            for (draw = 0; draw < count; draw++) {
                if (visible[draw]) draw_world_quad(packet + layer, matrices[draw], 1);
            }
        }
    }
    packet[0].tex0 = GetEffectTextureDescriptor(g_quad_packet_texture_id_l02);
    for (uvIndex = 0; uvIndex < 4; uvIndex++) {
        packet[0].uv[uvIndex][0] = g_quad_packet_uv_table_gp[uvIndex][0];
        packet[0].uv[uvIndex][1] = g_quad_packet_uv_table[uvIndex][1];
        packet[0].colors[uvIndex] = g_quad_packet_color_pair[uvIndex & 1];
    }
    set_identity_matrix(identity);
    {
    int objectIndex;
    for (objectIndex = 0; objectIndex < count; objectIndex++) {
        int vertex;
        float *geometry;
        if (!visible[objectIndex]) continue;
        FastVecSub(point, g_camera_l02.pos, matrices[objectIndex] + 12);
        FastVecCross(normal, matrices[objectIndex], point);
        normal[3] = 1.0f;
        qcopy(identity + 12, matrices[objectIndex] + 12);
        geometry = (float *)g_quad_packet_extents_gp;
        {
            float *g = geometry;
            float (*vertex_ptr)[4] = packet[0].corners;
            float (*lower_end)[4], (*all_end)[4];
            do {
                float extent = g[2];
                offsetAddress = offset;
                lower_end = g_quad_packet_extents;
                lower_end += 2;
                if ((int)g < (int)lower_end) extent += g_quad_packet_extent_step;
                else extent -= g_quad_packet_extent_step;
                vec_scale_to_length(*vertex_ptr, normal, extent);
                vec_scale_to_length(offset, matrices[objectIndex], g[0]);
                g += 4;
                FastVecAdd(*vertex_ptr, *vertex_ptr, offset);
                vertex_ptr++;
                all_end = g_quad_packet_extents;
                all_end += 4;
            } while ((int)g < (int)all_end);
        }
        draw_world_quad(packet, identity, 0);
        for (vertex = 0; vertex < 4; vertex++) {
            float extent = geometry[vertex * 4 + 2];
            if (vertex < 2) extent += g_quad_packet_extent_step;
            else extent -= g_quad_packet_extent_step;
            vec_scale_to_length(offset, normal, extent * -2.0f);
            FastVecAdd(packet[0].corners[vertex], packet[0].corners[vertex], offset);
        }
        draw_world_quad(packet, identity, 0);
        *(VecQuad *)offset = 0;
        offset[0] = 2.666f;
        offset[3] = 1.0f;
        transform_vector(offset, offsetAddress, matrices[objectIndex]);
        frame = math_random_float_range(0.0f, 1.0f);
        color = FastTweenColor(g_quad_packet_colors_gp, g_quad_packet_colors[1], frame);
        frame = math_random_angle();
        gfx_draw_billboard_quad(offset, 11, color, 1, 2.0f, 0.0f, frame);
        frame = math_random_float_range(0.0f, 1.0f);
        color = FastTweenColor(g_quad_packet_colors[2], g_quad_packet_colors[3], frame);
        frame = math_random_angle();
        gfx_draw_billboard_quad(offset, 11, color, 1, 2.75f, 0.0f, frame);
        frame = math_random_angle();
        gfx_draw_billboard_quad(offset, 49, color, 1, 2.75f, 0.0f, frame);
    }
    }
}
