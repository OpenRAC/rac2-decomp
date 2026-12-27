#include "common.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00;

/* The two bodies below have more than one copy in the levels, and which copy this
   program calls changes from one program to the next: the retail's call is read from
   the bytes, so the name carries no address. */
extern void blast_reset_record_any(char *p);

extern void vec_scale_four_b_any(char *p, float scale);

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet.
   Its own unit: the two bodies it calls are C in part_spawn_spark_burst_3.c, and a call inside one
   object fixes the distance between the two, which the retail does not keep in every
   level.  From here both calls are global and the linker places them per program. */
/* Draws one glowing sprite at a position, turned to face the aim point, with the given colour, size and blend. */
void gfx_draw_aimed_sprite(float *position, int colorRgb, int alpha, char *texture, int blendFlags,
                       float sizeScale, float roll, float offsetScale)
{
    WorldQuad drawPacket;
    float orientation[16];
    float aim[4];
    float towardAim[4];
    long long textureReg;

    blast_reset_record_any(&drawPacket);
    textureReg = GetEffectTextureDescriptor(texture);

    drawPacket.alpha = ((long long)blendFlags << 2) | 0x8000000040LL;
    drawPacket.tex1 = GS_TEX1_SMOOTH;
    drawPacket.colors[3] = colorRgb + (alpha << 24);
    drawPacket.colors[2] = colorRgb + (alpha << 24);
    drawPacket.colors[1] = colorRgb + (alpha << 24);
    drawPacket.colors[0] = colorRgb + (alpha << 24);
    drawPacket.clamp = 0LL;
    drawPacket.tex0 = textureReg;

    aim[3] = 0.0f;
    aim[2] = fast_arc_tan(g_camera_l00.pos[0] - position[0],
                            g_camera_l00.pos[1] - position[1]);
    aim[1] = -fast_arc_tan(vec_distance_xy(position, g_camera_l00.pos),
                             g_camera_l00.pos[2] - position[2]);
    aim[0] = roll;

    euler_to_matrix(orientation, aim);
    FastVecSub(towardAim, g_camera_l00.pos, position);
    vec_scale_to_length(towardAim, towardAim, offsetScale);

    orientation[12] = position[0] + towardAim[0];
    orientation[13] = position[1] + towardAim[1];
    orientation[14] = position[2] + towardAim[2];
    orientation[15] = 1.0f;

    vec_scale_four_b_any(&drawPacket, sizeScale);
    draw_world_quad(&drawPacket, orientation, 0);
}
