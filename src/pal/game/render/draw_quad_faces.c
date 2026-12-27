/* DrawQuadFaces_pal, the PAL copy of DrawQuadFaces: the same C. */
/* DrawQuadFaces_pal: -G8 unit. The counter steps through an inline helper so PRE leaves the increment
 * alone, and the second loop's table base uses the _1 alias so its %hi stays out of PRE. The initial
 * values fix the order and bucket count of the PRE expressions, which sets the two spill slots. */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"
#include "structs/vector.h"
#include "structs/gs_packet.h"
#include <stddef.h>

/* The private data of the object, as far as this file uses it. */
typedef struct DrawQuadFacesVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
} DrawQuadFacesVars;

typedef struct { short vertex, uv; } FaceCorner;
typedef struct { FaceCorner corner[4]; } QuadFace;

typedef struct {
    Vec4 vertex[4];
    unsigned int color[4];
    TexCoord uv[4];
    long long tag[4];
    Vec4 matrix[4];
} RenderPacket;

extern CameraSystem g_camera;
extern long long g_screen_fade_texture_desc;
extern int g_quad_packet_tag_bits_base __attribute__((sda));
extern int g_quad_packet_tag_bits_mid_a __attribute__((sda));
extern int g_quad_packet_tag_bits_mid_b __attribute__((sda));
extern int g_quad_packet_tag_bits_mid_c __attribute__((sda));
extern int g_quad_packet_tag_bits_high __attribute__((sda));
extern unsigned int g_quad_packet_color __attribute__((sda));
extern QuadFace g_distortion_quad_faces[];
extern Vec4 g_distortion_quad_vertices[];
extern TexCoord g_blast_uv_angles[];
extern TexCoord D_00235D00_1[];

static inline void ClampUnit(float *value)
{
    if (*value > 1.0f) {
        *value = 1.0f;
    } else if (*value < 0.0f) {
        *value = 0.0f;
    }
}

static inline void NextFace(int *value)
{
    *value = *value + 1;
}

/* Draws the distorting quad faces of the blast over the screen and turns the wobble angles (PAL: same as USA v1.01). */
void DrawQuadFaces_pal(Moby *object)
{
    RenderPacket packet;
    Vec4 up;
    Vec4 difference;
    DrawQuadFacesVars *state;
    int face;
    int corner = 0;
    FaceCorner *quad = 0;
    QuadFace *faces = 0;
    TexCoord *phase;

    state = object->pvars;
    packet.tag[1] = g_screen_fade_texture_desc;
    packet.tag[2] = GS_TEX1_SMOOTH;
    packet.tag[3] = (long long)g_quad_packet_tag_bits_base;
    packet.tag[3] |= (long long)g_quad_packet_tag_bits_mid_a << 2;
    packet.tag[3] |= (long long)g_quad_packet_tag_bits_mid_b << 4;
    packet.tag[3] |= (long long)g_quad_packet_tag_bits_mid_c << 6;
    packet.tag[3] |= (long long)g_quad_packet_tag_bits_high << 32;
    packet.tag[0] = 0;

    moby_get_facing_direction(g_hero.motion.body_center, &up);
    FastVecSub(&difference, g_camera.pos, g_hero.motion.body_center);
    vec_scale_to_length(packet.matrix, &difference, 1.0f);
    FastVecCross(&packet.matrix[1], packet.matrix, &up);
    vec_scale_to_length(&packet.matrix[1], &packet.matrix[1], 1.0f);
    FastVecCross(&packet.matrix[2], &packet.matrix[1], packet.matrix);
    vec_scale_to_length(&difference, &difference, 2.0f);
    packet.matrix[3].f[0] = g_hero.motion.body_center[0] + difference.f[0];
    packet.matrix[3].f[1] = g_hero.motion.body_center[1] + difference.f[1];
    packet.matrix[3].f[2] = g_hero.motion.body_center[2] + difference.f[2];
    packet.matrix[3].f[3] = 1.0f;

    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = g_quad_packet_color;

    {
        char *u = (char *)&packet + offsetof(RenderPacket, uv);
        char *v;

        face = 0;
        do {
            faces = g_distortion_quad_faces;
            quad = faces[face].corner;
            v = (char *)&packet + offsetof(RenderPacket, uv) + sizeof(float);
            u = (char *)&packet + offsetof(RenderPacket, uv);
            for (corner = 0; corner < 4; corner++) {
                int index = quad[corner].uv;

                FastVecScale(&packet.vertex[corner], &g_distortion_quad_vertices[quad[corner].vertex], state->unk_14 * 4.0f);
                transform_vector(&packet.vertex[corner], &packet.vertex[corner], packet.matrix);
                gfx_world_to_screen_unit(&packet.vertex[corner], &packet.uv[corner].u, &packet.uv[corner].v);
                *(float *)u += FastCos(g_blast_uv_angles[index].u) * 0.01f;
                *(float *)v += FastCos(g_blast_uv_angles[index].v) * 0.02f;
                ClampUnit((float *)u);
                ClampUnit((float *)v);
                v += 8;
                u += 8;
            }
            draw_world_quad(&packet, 0, 0);
            NextFace(&face);
        } while (face < 127);
    }

    phase = D_00235D00_1;
    face = 136;
    do {
        phase->u = FastAddRotations(phase->u, PAL_SPEED(DEG(36)));
        phase->v = FastAddRotations(phase->v, PAL_SPEED(DEG(18)));
        phase++;
        face--;
    } while (face >= 0);
}
