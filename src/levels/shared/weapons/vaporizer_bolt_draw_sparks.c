#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/math.h"
#include "game/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VaporizerBolt2Vars {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 unk_1A;
} VaporizerBolt2Vars;

typedef union { VecQuad q; struct { float x, y, z, w; } f; } Vector;
typedef struct { Vector vertices[4]; unsigned int colors[4]; float uv[8]; long zero, texture, state, flags; } Packet;
extern int g_vaporizer_spark_alpha __attribute__((sda));
extern float g_vaporizer_spark_blend_scale __attribute__((sda));
extern int g_vaporizer_spark_color_end __attribute__((sda));
extern int g_vaporizer_spark_color_start __attribute__((sda));
extern int g_hero_locked_flag;
extern Vector g_camera_l00_position;
extern Vector g_billboard_corner_table[4];

/* Draws every active spark sprite of the bolt. Each one fades, changes size and colour, and is
   turned to face the camera. */
void vaporizer_bolt_draw_sparks(Moby *object)
{
    Packet packet;
    Vector up, matrix[4], point, rotated;
    VaporizerBolt2Vars *context = object->pvars;
    char *base, *table;
    Particle *particle;
    float alpha, sizeX, t, width, height, pulseX, pulseY, phaseCos, phaseSin, rotationCos, rotationSin, blend;
    int alphaByte, offset, i, j;
    unsigned int color;
    float zero;

    table = level_get_slot_body(MOBY_CLASS_VAPORIZER, context->unk_1A);
    base = table + *(int *)(level_get_slot_header(MOBY_CLASS_VAPORIZER, context->unk_1A) + 4);
    up.q = 0;
    up.f.z = 1.0f;
    up.f.w = 1.0f;
    alpha = IntToFloat(g_vaporizer_spark_alpha);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
        alpha *= 0.5f;
    gfx_init_quad_packet_state(&packet, 0x36, 0, 0x80);
    packet.uv[0] = 0.0f;
    packet.uv[1] = 0.0f;
    packet.uv[2] = 0.0f;
    packet.uv[3] = 1.0f;
    packet.uv[4] = 1.0f;
    packet.uv[5] = 0.0f;
    packet.uv[6] = 1.0f;
    packet.uv[7] = 1.0f;
    zero = packet.uv[0];
    for (i = 0; i < 120; i++) {
        particle = (Particle *)(i * 0x40 + (int)base);
        if ((*(short *)((char *)particle + 0x12)) != 0) {
            t = (float)(*(short *)((char *)particle + 0x10)) * particle->position[1];
            alphaByte = FloatToInt(alpha * t) << 24;
            blend = math_wrap_angle_to_pi(t * 3.1415927f * g_vaporizer_spark_blend_scale);
            blend = math_fabs(FastSin(blend));
            color = alphaByte | FastTweenColor(g_vaporizer_spark_color_start, g_vaporizer_spark_color_end, blend);
            packet.colors[3] = color;
            packet.colors[2] = color;
            packet.colors[1] = color;
            packet.colors[0] = color;
            width = (*(float *)((char *)particle + 0x24)) + ((*(float *)((char *)particle + 0x20)) - (*(float *)((char *)particle + 0x24))) * t;
            height = (*(float *)((char *)particle + 0x2C)) + ((*(float *)((char *)particle + 0x28)) - (*(float *)((char *)particle + 0x2C))) * t;
            (*(float *)((char *)particle + 0x30)) = FastAddRotations((*(float *)((char *)particle + 0x30)), (*(float *)((char *)particle + 0x34)));
            phaseCos = FastCos((*(float *)((char *)particle + 0x30)));
            pulseX = (*(float *)((char *)particle + 0x38)) * width * phaseCos;
            phaseSin = FastSin((*(float *)((char *)particle + 0x30)));
            pulseY = (*(float *)((char *)particle + 0x3C)) * height * phaseSin;
            matrix[3].q = (*(VecQuad *)((char *)particle + 0x0));
            FastVecSub(matrix, &g_camera_l00_position, &matrix[3]);
            vec_scale_to_length(matrix, matrix, 1.0f);
            if (g_hero_locked_flag != 0)
                gravity_get_up_direction((char *)&matrix[3], (char *)&up, 1);
            sizeX = width + pulseX;
            height = height + pulseY;
            FastVecCross(&matrix[1], matrix, &up);
            vec_scale_to_length(&matrix[1], &matrix[1], 1.0f);
            FastVecCross(&matrix[2], &matrix[1], matrix);
            matrix[3].f.w = 1.0f;
            matrix[2].f.w = zero;
            matrix[1].f.w = zero;
            matrix[0].f.w = zero;
            rotationCos = FastCos(particle->position[2]);
            rotationSin = FastSin(particle->position[2]);
            for (j = 0; j < 4; j++) {
                point.f.y = g_billboard_corner_table[j].f.y * sizeX;
                point.f.x = g_billboard_corner_table[j].f.x;
                point.f.z = g_billboard_corner_table[j].f.z * height;
                rotated.f.y = point.f.y * rotationCos - point.f.z * rotationSin;
                rotated.f.z = point.f.y * rotationSin + point.f.z * rotationCos;
                rotated.f.x = point.f.x;
                rotated.f.w = 1.0f;
                transform_vector(&packet.vertices[j], &rotated, matrix);
            }
            draw_world_quad(&packet, 0, 0);
        }
    }
}
