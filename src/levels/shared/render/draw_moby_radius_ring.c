#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "structs/world_quad.h"
#include "pvars/radius_ring.h"

extern int g_ring_tex_flags_table[4] __attribute__((sda));
extern int g_ring_texture __attribute__((sda));
extern unsigned int g_ring_l13_vertex_color __attribute__((sda));
extern float g_ring_uv_table[4][2] __attribute__((sda));
extern float g_ring_l13_uv_v_table[] __attribute__((sda));
extern float g_ring_vertex_z __attribute__((sda));

/* Draws the growing glowing ring effect of the warp ring as a circle of flat strips. */
void DrawMobyRadiusRing(void *opaque) {
    Moby *object = opaque;
    int uvIndex;
    WorldQuad packet;
    float matrix[16] __attribute__((aligned(16)));
    RadiusRingVars *private = object->pvars;
    float thickness;
    float radius;
    float fade;
    float angle;
    int i;
    int j;
    int next;
    Vec4f *vertex;
    copy_matrix_rotation(matrix, object->rot_rows);
    qcopy(matrix + 12, object->position);
    packet.tex0 = GetEffectTextureDescriptor(g_ring_texture);
    {
        long long state = g_ring_tex_flags_table[0];
        state |= (long long)g_ring_tex_flags_table[1] << 2;
        state |= (long long)g_ring_tex_flags_table[2] << 4;
        state |= (long long)g_ring_tex_flags_table[3] << 6;
        packet.alpha = state | 0x8000000000ULL;
    }
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.clamp = GS_CLAMP_REPEAT;
    for (uvIndex = 0; uvIndex < 4; uvIndex++) {
        packet.uv[uvIndex][0] = g_ring_uv_table[uvIndex][0];
        packet.uv[uvIndex][1] = g_ring_l13_uv_v_table[uvIndex * 2];
        packet.colors[uvIndex] = g_ring_l13_vertex_color;
    }
    thickness = 0.1f;
    {
        float delta = private->radius;
        float maximum = 1.15f;
        if (delta < maximum) {
            radius = delta;
            delta = maximum - radius;
            maximum = 1.0f;
            fade = delta + delta;
            if (fade > maximum) fade = maximum;
            else if (fade < 0.0f) fade = 0.0f;
            thickness = fade + 0.1f;
            if (radius < 0.65f) g_hero.hide_hero = 1;
            else g_hero.hide_hero = 0;
        }
    }
    for (i = 0; i < 32; i = next) {
        j = 0;
        next = i + 1;
        vertex = packet.corners;
        for (; j < 4; j++, vertex++) {
            angle = (float)(i + j / 2) * 0.19637252f - 3.14159f;
            vertex->x = FastCos(angle) * private->radius;
            vertex->y = FastSin(angle) * private->radius;
            vertex->z = 0.0f;
            vertex->z = (j & 1) ? g_ring_vertex_z + thickness : g_ring_vertex_z - thickness;
            vertex->w = 1.0f;
        }
        draw_world_quad(&packet, matrix, 0);
    }
}
