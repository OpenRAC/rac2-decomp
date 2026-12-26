#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawBeamSegmentsOrRibbonsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1C;
} DrawBeamSegmentsOrRibbonsVars;

extern char g_camera_l00_position[];
extern char g_lightning_strand_points[];
extern float g_clank_zapper_cone_angle __attribute__((sda));
extern float g_clank_zapper_normal_length __attribute__((sda));
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void draw_world_quad(void *, int, int);
extern void DrawRibbonWithHalo(void *, int, int, float, float, float, int, int, int);

/* Draws two camera-facing beam segments outside the angle threshold,
 * or four glowing point chains with intensity selected by the state flag. */
void DrawBeamSegmentsOrRibbons(Moby *object)
{
    struct {
        float position[16];
        int color[4];
        float uv[8];
        char tail[32];
    } buffer;
    char *packet = (char *)&buffer;
    float delta[4], camera[4], normal[4];
    char *position, *third, *start, *end;
    DrawBeamSegmentsOrRibbonsVars *state = object->pvars;
    Hero *globals = &g_hero;
    char *target = globals->beam_target;
    float angle = fast_arc_tan(*(float *)(target + 0x10) - globals->motion.pos[0],
                               *(float *)(target + 0x14) - globals->motion.pos[1]);

    angle = FastDiffRots(angle, globals->motion.rot[2]);
    if (g_clank_zapper_cone_angle * 0.017453294f < angle) {
        if (state->unk_1C) {
            gfx_init_quad_packet_state(packet, 0x17, 1, 0x80);
            position = object->position;
            *(int *)(packet + 0x40) = *(int *)(packet + 0x44) =
                *(int *)(packet + 0x48) = *(int *)(packet + 0x4c) =
                (state->unk_10 << 27) | 0xa0aff;
            start = (char *)state + 0x30;
            end = (char *)state + 0x60;
            third = (char *)state + 0x70;

            *(int *)(packet + 0x48) = *(int *)(packet + 0x4c) = (state->unk_10 << 27) | 0xa0aff;
            buffer.uv[0] = 0.0f;
            buffer.uv[1] = 0.0f;
            buffer.uv[2] = 0.0f;
            buffer.uv[3] = 1.0f;
            buffer.uv[4] = 1.0f;
            buffer.uv[5] = 0.0f;
            buffer.uv[6] = 1.0f;
            buffer.uv[7] = 1.0f;
            FastVecSub(delta, start, end);
            FastVecSub(camera, position, g_camera_l00_position);
            FastVecCross(normal, camera, delta);
            vec_scale_to_length(normal, normal, g_clank_zapper_normal_length);
            FastVecAdd(packet, start, normal);
            FastVecSub(packet + 0x10, start, normal);
            FastVecAdd(packet + 0x20, end, normal);
            FastVecSub(packet + 0x30, end, normal);
            draw_world_quad(packet, 0, 0);
            draw_world_quad(packet, 0, 0);
            FastVecSub(delta, start, third);
            FastVecSub(camera, position, g_camera_l00_position);
            FastVecCross(normal, camera, delta);
            vec_scale_to_length(normal, normal, g_clank_zapper_normal_length);
            FastVecAdd(packet, start, normal);
            FastVecSub(packet + 0x10, start, normal);
            FastVecAdd(packet + 0x20, third, normal);
            FastVecSub(packet + 0x30, third, normal);
            draw_world_quad(packet, 0, 0);
            draw_world_quad(packet, 0, 0);
        }
    } else if (state->unk_1C) {
        DrawRibbonWithHalo(g_lightning_strand_points, 70, 70, 0.2f, 0.35f, 0.2f, 10, 0x7f7f7f, 0x10ff10);
        DrawRibbonWithHalo(g_lightning_strand_points + 0xa0, 32, 32, 0.1f, 0.19f, 0.2f, 10, 0x7f7f7f, 0xff1010);
        DrawRibbonWithHalo(g_lightning_strand_points + 0x140, 32, 32, 0.1f, 0.19f, 0.2f, 10, 0x7f7f7f, 0xff1010);
        DrawRibbonWithHalo(g_lightning_strand_points + 0x1e0, 32, 32, 0.1f, 0.19f, 0.2f, 10, 0x7f7f7f, 0xff1010);
    } else {
        DrawRibbonWithHalo(g_lightning_strand_points, 50, 50, 0.07f, 0.15f, 0.2f, 10, 0x7f7f7f, 0x20ff20);
        DrawRibbonWithHalo(g_lightning_strand_points + 0xa0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7f7f7f, 0x10ffff);
        DrawRibbonWithHalo(g_lightning_strand_points + 0x140, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7f7f7f, 0x10ffff);
        DrawRibbonWithHalo(g_lightning_strand_points + 0x1e0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7f7f7f, 0x10ffff);
    }
}
