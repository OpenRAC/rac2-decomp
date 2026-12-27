#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "pvars/water_sheet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/level_floors.h"

extern float g_frame_delta_scale;
extern LevelChunks g_level_chunks_l09;
extern VecQuad g_water_sheet_prev_pos SDATA(D_L09_001B3100);
extern CameraSystem g_camera_l09;
extern Cuboid *g_cuboids_l09;
extern TexCoord g_water_layer_uv_offsets[] MACRO_ADDR;
extern float g_water_sheet_uv_scales[] SDATA(D_L09_001AEC38);
extern float g_water_sheet_u_speeds[] SDATA(D_L09_001AEC48);
extern float g_water_sheet_v_speeds[] MACRO_ADDR;
extern float g_water_sheet_z MACRO_ADDR;
extern float g_water_sheet_base_z MACRO_ADDR;
extern int g_level_frame_count_l09;

extern void water_sheet_draw(void *);

/* Per-frame update of the water sheet object: scrolls the water textures with the hero movement, bobs the water height with a wave, and queues the water draw. */
void water_sheet_update(Moby *object)
{
    WaterSheetVars *state = object->pvars;
    float delta[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    int i, index;
    int found;
    int *scan;

    if (g_level_chunks_l09.current != state->needed_limit)
        return;
    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 255;
        for (i = 0; i < 2; i++) {
            g_water_layer_uv_offsets[i].u = 0.0f;
            g_water_layer_uv_offsets[i].v = 0.0f;
        }
        qcopy(&g_water_sheet_prev_pos, g_camera_l09.pos);
        g_water_sheet_base_z = state->base_height;
        return;
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (*(int *)((u8 *)state + (0x40 + i * 4)) == -1)
            continue;
        if (IsPointInCuboid(g_hero.motion.pos, *(int *)((u8 *)state + (0x40 + i * 4)))) {
            { g_hero.dive_lockout = 0; }
            found = 1;
            break;
        }
    }
    if (found)
        return;
    g_water_sheet_base_z = state->base_height;
    scan = (int *)state->regions;
    for (i = 0; i < 4; i++) {
        if (scan[i] == -1)
            continue;
        if (IsPointInCuboid(g_hero.motion.pos, scan[i])) {
            g_water_sheet_base_z = g_cuboids_l09[scan[i]].position[2] + 0.15f;
            break;
        }
    }
    { g_hero.dive_lockout = 2; }
    FastVecSub(delta, g_camera_l09.pos, &g_water_sheet_prev_pos);
    qcopy(&g_water_sheet_prev_pos, g_camera_l09.pos);
    if (!(state->lowest_camera_z < g_camera_l09.pos[2]))
        return;

    for (i = 0; i < 2; i++) {
        float numerator = g_water_sheet_uv_scales[i] + g_water_sheet_uv_scales[i];
        float denominator = state->wave_size * 5.0f;
        float scale = numerator / denominator;
        FastVecScale(scaled, delta, scale);
        /* Preserve the ordered comparisons, including the exact-1 and NaN paths. */
        if (1.0f < scaled[0] || scaled[0] < 1.0f)
            scaled[0] -= IntToFloat(FloatToInt(scaled[0]));
        if (1.0f < scaled[1] || scaled[1] < 1.0f)
            scaled[1] -= IntToFloat(FloatToInt(scaled[1]));
        g_water_layer_uv_offsets[i].u += scaled[0];
        g_water_layer_uv_offsets[i].v += scaled[1];
        if (1.0f < g_water_layer_uv_offsets[i].u)
            g_water_layer_uv_offsets[i].u -= 1.0f;
        if (g_water_layer_uv_offsets[i].u < -1.0f)
            g_water_layer_uv_offsets[i].u += 1.0f;
        if (1.0f < g_water_layer_uv_offsets[i].v)
            g_water_layer_uv_offsets[i].v -= 1.0f;
        if (g_water_layer_uv_offsets[i].v < -1.0f)
            g_water_layer_uv_offsets[i].v += 1.0f;
    }
    g_water_sheet_z = g_water_sheet_base_z +
        FastSin(IntToFloat(g_level_frame_count_l09 % 360) *
                     0.017444445f - 3.14f) * state->wave_height;
    for (i = 0; i < 2; i++) {
        g_water_layer_uv_offsets[i].u += g_water_sheet_u_speeds[i * 2] * g_frame_delta_scale;
        if (1.0f < g_water_layer_uv_offsets[i].u)
            g_water_layer_uv_offsets[i].u -= 1.0f;
        if (g_water_layer_uv_offsets[i].u < -1.0f)
            g_water_layer_uv_offsets[i].u += 1.0f;
        g_water_layer_uv_offsets[i].v += g_water_sheet_v_speeds[i * 2] * g_frame_delta_scale;
        if (1.0f < g_water_layer_uv_offsets[i].v)
            g_water_layer_uv_offsets[i].v -= 1.0f;
        if (g_water_layer_uv_offsets[i].v < -1.0f)
            g_water_layer_uv_offsets[i].v += 1.0f;
    }
    if (state->is_shown)
        gfx_add_draw_callback_second(water_sheet_draw, object);
    else
        gfx_add_draw_callback_first(water_sheet_draw, object);
}
