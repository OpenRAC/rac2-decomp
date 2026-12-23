#include "common.h"

/* func_L06_00403130 updates the level's water sheet; RAC1's ocean_pokitaru_update
 * (homing_missile_and_water_sheet.c) is its counterpart. Its draw callback is
 * func_L06_00402570 (L06_00402570.c), which reads the same layer tables. */

typedef int OceanQuad __attribute__((mode(TI)));
typedef union { OceanQuad q; float f[4]; } OceanVector;
typedef struct { float u, v; } OceanUV;

typedef struct {
    int drawMode;          /* 0x00: its sign selects the draw list */
    char pad04[0x10];
    float level;           /* 0x14 */
    float scale;           /* 0x18 */
    char pad1C[0x4];
    float limit;           /* 0x20 */
    char pad24[0xC];
    int outerArea;         /* 0x30 */
    int innerArea;         /* 0x34 */
    int water_id;          /* 0x38 */
    float amplitude;       /* 0x3C */
} OceanVars;

typedef struct {
    char pad00[0x20];
    unsigned char state;   /* 0x20 */
    char pad21[0xF];
    unsigned char f30;     /* 0x30 */
    char pad31[0x37];
    OceanVars *vars;       /* 0x68 */
} OceanMoby;

typedef struct {
    char pad000[0x80];
    float position[4];     /* 0x80 */
    char pad090[0x16E];
    short waterState;      /* 0x1FE */
    char pad200[0x2094];
    int action;            /* 0x2294 */
    int pad2298;
    int animation;         /* 0x229C */
} OceanHero;

typedef struct {
    char pad000[0x140];
    OceanVector pos;       /* 0x140 */
    float f150, f154;
    float angle;           /* 0x158 */
} OceanCamera;

extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void gfx_add_draw_callback_second(void (*)(void *), void *);
extern void DrawOceanWaterSheet(void *);
extern int IsPointInCuboid(void *, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern float math_fast_sin_or_cos_b(float);

extern OceanHero g_hero_state;
extern OceanCamera g_camera_state;
extern int g_water_state_word;
extern int g_current_map_index __attribute__((sda));
extern float g_frame_delta_scale __attribute__((sda));
extern int g_level_trigger_flag __attribute__((sda));
extern int g_hero_l06_override_flag __attribute__((sda));
extern int g_game_l06_frame_counter __attribute__((sda));
extern float g_water_surface_height __attribute__((sda));
extern float g_water_l06_base_height __attribute__((sda));
extern OceanVector g_water_basis_matrix[];
extern OceanVector g_water_axes_matrix[3] __attribute__((sda));
extern OceanUV g_water_layer_offsets[] __attribute__((sda));
extern OceanVector g_water_prev_camera_pos SDATA(D_L06_001B3260);
extern float g_ocean_layer_scales[] SDATA(D_L06_001B0060);
/* Layer scroll speeds: retail reads the u column through $gp and the v column
 * (0x001B0074) through an absolute address, so the table has both views. */
extern OceanUV g_ocean_uv_speeds[] __attribute__((sda));
extern OceanUV D_L06_001B0070_gp[] SDATA(D_L06_001B0070);

/* Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the
   hero state whether the sheet's water applies to him, scrolls the two texture layers with
   camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. */
void UpdateOceanWaterSheet(OceanMoby *moby)
{
    OceanVector camera_motion, layer_motion;
    OceanVars *vars = moby->vars;
    float scroll_range, wave_angle;
    int i;

    if (g_water_state_word != vars->water_id)
        return;
    if (g_current_map_index == 13 && g_hero_state.position[2] < 88.0f && g_hero_state.action != 116)
        return;
    if (g_current_map_index == 11 && g_level_trigger_flag != 0)
        return;
    g_water_l06_base_height = vars->level;
    if (moby->state == 0) {
        moby->state = 1;
        moby->f30 = 0xFF;
        qcopy(&g_water_axes_matrix[0], &g_water_basis_matrix[0]);
        qcopy(&g_water_axes_matrix[1], &g_water_basis_matrix[1]);
        qcopy(&g_water_axes_matrix[2], &g_water_basis_matrix[2]);
        for (i = 0; i < 2; i++) {
            g_water_layer_offsets[i].u = 0.0f;
            g_water_layer_offsets[i].v = 0.0f;
        }
        qcopy(&g_water_prev_camera_pos, &g_camera_state.pos);
        g_water_l06_base_height = vars->level;
        return;
    }
    if (IsPointInCuboid(g_hero_state.position, vars->outerArea)) {
        g_hero_state.waterState = 0;
        return;
    }
    if (IsPointInCuboid(g_hero_state.position, vars->innerArea) && g_current_map_index != 13 &&
        (vars->water_id != 0 || g_camera_state.angle > 0.031f || g_camera_state.angle < -1.62f ||
         (unsigned int)(g_hero_state.animation - 17) < 2)) {
        g_hero_state.waterState = 0;
        return;
    }
    if (IsPointInCuboid(g_hero_state.position, vars->innerArea)) {
        g_hero_state.waterState = 0;
        return;
    }
    scroll_range = vars->scale;
    if (g_hero_state.action == 28 || g_hero_l06_override_flag != 0) {
        if (scroll_range > 32.0f)
            scroll_range = 32.0f;
    }
    g_hero_state.waterState = 2;
    FastVecSub(&camera_motion, &g_camera_state.pos, &g_water_prev_camera_pos);
    qcopy(&g_water_prev_camera_pos, &g_camera_state.pos);
    if (!(g_camera_state.pos.f[2] > vars->limit))
        return;
    for (i = 0; i < 2; i++) {
        float layer_scale = g_ocean_layer_scales[i] + g_ocean_layer_scales[i];
        FastVecScale(&layer_motion, &camera_motion, layer_scale / (scroll_range * 5.0f));
        if (layer_motion.f[0] > 1.0f || layer_motion.f[0] < 1.0f)
            layer_motion.f[0] -= IntToFloat(FloatToInt(layer_motion.f[0]));
        if (layer_motion.f[1] > 1.0f || layer_motion.f[1] < 1.0f)
            layer_motion.f[1] -= IntToFloat(FloatToInt(layer_motion.f[1]));
        g_water_layer_offsets[i].u += layer_motion.f[0];
        g_water_layer_offsets[i].v += layer_motion.f[1];
        if (g_water_layer_offsets[i].u > 1.0f)
            g_water_layer_offsets[i].u -= 1.0f;
        if (g_water_layer_offsets[i].u < -1.0f)
            g_water_layer_offsets[i].u += 1.0f;
        if (g_water_layer_offsets[i].v > 1.0f)
            g_water_layer_offsets[i].v -= 1.0f;
        if (g_water_layer_offsets[i].v < -1.0f)
            g_water_layer_offsets[i].v += 1.0f;
    }
    wave_angle = IntToFloat(g_game_l06_frame_counter % 360) * 0.017444445f - 3.14f;
    g_water_surface_height = g_water_l06_base_height + math_fast_sin_or_cos_b(wave_angle) * vars->amplitude;
    for (i = 0; i < 2; i++) {
        g_water_layer_offsets[i].u += D_L06_001B0070_gp[i].u * g_frame_delta_scale;
        if (g_water_layer_offsets[i].u > 1.0f)
            g_water_layer_offsets[i].u -= 1.0f;
        if (g_water_layer_offsets[i].u < -1.0f)
            g_water_layer_offsets[i].u += 1.0f;
        g_water_layer_offsets[i].v += g_ocean_uv_speeds[i].v * g_frame_delta_scale;
        if (g_water_layer_offsets[i].v > 1.0f)
            g_water_layer_offsets[i].v -= 1.0f;
        if (g_water_layer_offsets[i].v < -1.0f)
            g_water_layer_offsets[i].v += 1.0f;
    }
    if (vars->drawMode < 0)
        gfx_add_draw_callback_second(DrawOceanWaterSheet, moby);
    else
        gfx_add_draw_callback_first(DrawOceanWaterSheet, moby);
}
