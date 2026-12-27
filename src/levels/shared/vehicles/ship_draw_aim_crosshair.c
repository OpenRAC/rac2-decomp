#include "common.h"
#include "pvars/hero_ship.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"

typedef struct { s16 vertex, texture; } SpriteIndex;
extern int g_current_map_index;
extern CameraSystem g_camera_l05;
extern float g_aim_crosshair_vertices[][4];
extern float g_aim_crosshair_uvs[][2];
/* One table: retail addresses its vertex fields through $gp and its texture fields absolutely. */
extern SpriteIndex g_ship_crosshair_sprites[4][4] MACRO_ADDR;
extern SpriteIndex indices_gp[4][4] SDATA(D_L05_001B1C40);
extern int g_ship_crosshair_blend_a SDATA(D_L05_001B1C80);
extern int g_ship_crosshair_blend_b SDATA(D_L05_001B1C84);
extern int g_ship_crosshair_blend_c SDATA(D_L05_001B1C88);
extern int g_ship_crosshair_blend_d SDATA(D_L05_001B1C8C);
extern int g_ship_crosshair_blend_e SDATA(D_L05_001B1C90);
extern u32 g_ship_crosshair_color SDATA(D_L05_001B1C94);
extern float g_ship_crosshair_scale SDATA(D_L05_001B1C98);

/* Draws the object's four textured quads, each with four corners taken from the index table,
   in a basis facing the camera. */
/* Draws the ship's aiming mark as four small sprites facing the camera. */
void ship_draw_aim_crosshair(Moby *object)
{
    HeroShipVars *state = object->pvars;
    WorldQuad packet;
    float matrix[4][4];
    int i, j;
    u64 blend;
    if (g_current_map_index == LEVEL_YEEDIL)
        packet.tex0 = GetEffectTextureDescriptor(65);
    else
        packet.tex0 = GetEffectTextureDescriptor(63);
    packet.tex1 = GS_TEX1_SMOOTH;
    blend = (u64)g_ship_crosshair_blend_a;
    blend |= (u64)g_ship_crosshair_blend_b << 2;
    blend |= (u64)g_ship_crosshair_blend_c << 4;
    blend |= (u64)g_ship_crosshair_blend_d << 6;
    blend |= (u64)g_ship_crosshair_blend_e << 32;
    packet.alpha = blend;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = g_ship_crosshair_color;
    packet.clamp = GS_CLAMP_REPEAT;
    qcopy(matrix[3], state->aim_point);
    FastVecSub(matrix[0], g_camera_l05.pos, matrix[3]);
    vec_scale_to_length(matrix[0], matrix[0], 1.0f);
    FastVecCross(matrix[1], matrix[0], g_camera_l05.matrix[2]);
    vec_scale_to_length(matrix[1], matrix[1], 1.0f);
    FastVecCross(matrix[2], matrix[1], matrix[0]);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            int vertex = indices_gp[i][j].vertex;
            int texture = g_ship_crosshair_sprites[i][j].texture;
            FastVecScale(packet.corners[j], g_aim_crosshair_vertices[vertex], g_ship_crosshair_scale);
            packet.uv[j][0] = g_aim_crosshair_uvs[texture][0];
            packet.uv[j][1] = g_aim_crosshair_uvs[texture][1];
        }
        draw_world_quad(&packet, matrix, 0);
    }
}
