#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WaterSheetVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
} WaterSheetVars;

typedef int Quad __attribute__((mode(TI)));
typedef struct { float u, v; } ScrollLayer;

extern float g_frame_delta_scale;
extern int g_dobbo_limits[];
extern Quad g_water_sheet_prev_pos SDATA(D_L09_001B3100);
extern u8 g_camera_l09_position[];
extern u8 *g_dobbo_point_table;
extern ScrollLayer g_water_layer_uv_offsets[] MACRO_ADDR;
extern float g_water_sheet_uv_scales[] SDATA(D_L09_001AEC38);
extern float g_water_sheet_u_speeds[] SDATA(D_L09_001AEC48);
extern float g_water_sheet_v_speeds[] MACRO_ADDR;
extern float g_water_sheet_z MACRO_ADDR;
extern float g_water_sheet_base_z MACRO_ADDR;
extern int g_frame_l09_counter;

extern int IsPointInCuboid(void *, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int FloatToInt(float);
extern float IntToFloat(int), FastSin(float);
extern void water_sheet_draw(void *);
extern void gfx_add_draw_callback_second(void (*)(void *), void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);

/* Per-frame update of the water sheet object: scrolls the water textures with the hero movement, bobs the water height with a wave, and queues the water draw. */
void water_sheet_update(Moby *object)
{
    WaterSheetVars *state = object->pvars;
    float delta[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    int i, index;
    int found;
    int *scan;

    if (g_dobbo_limits[0] != state->unk_30)
        return;
    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 255;
        {
            for (i = 0; i < 2; i++) {
                g_water_layer_uv_offsets[i].u = 0.0f;
                g_water_layer_uv_offsets[i].v = 0.0f;
            }
        }
        qcopy(&g_water_sheet_prev_pos, g_camera_l09_position);
        g_water_sheet_base_z = state->unk_14;
        return;
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (*(int *)((u8 *)state + (0x40 + i * 4)) == -1)
            continue;
        if (IsPointInCuboid(&g_hero.motion, *(int *)((u8 *)state + (0x40 + i * 4)))) {
            { Hero *h = &g_hero; h->dive_lockout = 0; }
            found = 1;
            break;
        }
    }
    if (found)
        return;
    g_water_sheet_base_z = state->unk_14;
    scan = (int *)((u8 *)state + 0x50);
    for (i = 0; i < 4; i++) {
        if (scan[i] == -1)
            continue;
        if (IsPointInCuboid(&g_hero.motion, scan[i])) {
            g_water_sheet_base_z = *(float *)((g_dobbo_point_table + scan[i] * 128) + 0x38) + 0.15f;
            break;
        }
    }
    { Hero *h = &g_hero; h->dive_lockout = 2; }
    FastVecSub(delta, g_camera_l09_position, &g_water_sheet_prev_pos);
    qcopy(&g_water_sheet_prev_pos, g_camera_l09_position);
    if (!(state->unk_20 < *(float *)(g_camera_l09_position + 8)))
        return;

    for (i = 0; i < 2; i++) {
        float numerator = g_water_sheet_uv_scales[i] + g_water_sheet_uv_scales[i];
        float denominator = state->unk_18 * 5.0f;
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
        FastSin(IntToFloat(g_frame_l09_counter % 360) *
                     0.017444444820284843f - 3.140000104904175f) * state->unk_34;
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
    if (state->unk_38)
        gfx_add_draw_callback_second(water_sheet_draw, object);
    else
        gfx_add_draw_callback_first(water_sheet_draw, object);
}
