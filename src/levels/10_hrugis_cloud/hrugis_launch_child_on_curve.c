#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HrugisChildOnVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ f32 unk_260[4];
    /* 0x270 */ f32 unk_270[4];
    /* 0x280 */ f32 point_280[4];
    /* 0x290 */ f32 point_290[4];
    /* 0x2A0 */ u8 pad_2A0[0x28];
    /* 0x2C8 */ void *childpos;
    /* 0x2CC */ u8 pad_2CC[0x8];
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
} HrugisChildOnVars;


typedef int TI128 __attribute__((mode(TI)));

extern u8 *SpawnFreeLevelObjectById(s32, s32);
extern f32 fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, f32);
extern f32 math_ease_out_quad(f32);
extern f32 math_closest_point_on_segment(void *, void *, void *, void *);
extern u8 *g_curve_point_records MACRO_ADDR;
extern u8 g_mission_state[];
extern f32 g_child_curve_distance NOT_SDA;
extern s32 g_boss_flag_a __attribute__((sda));

/* Creates a small flying object next to the nearest of four marked spots and sets up the
   curved path it will follow towards the player. */
void hrugis_launch_child_on_curve(Moby *moby) {
    f32 up[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 scaled[4] __attribute__((aligned(16)));
    f32 closest[4] __attribute__((aligned(16)));
    f32 correction[4] __attribute__((aligned(16)));
    HrugisChildOnVars *vars = moby->pvars;
    u8 *best, *record, *target, *childpos;
    s32 *index;
    f32 distance, dist, scale;
    s32 i;
    *(TI128 *)up = 0;
    up[2] = 1.0f;
    if (vars->childpos) return;
    record = SpawnFreeLevelObjectById(0xF8D, 1);
    vars->childpos = record;
    distance = g_child_curve_distance;
    best = 0;
    for (index = (s32 *)((u8 *)vars + 0x2A0), i = 3; i >= 0; i--, index++) {
        record = g_curve_point_records + *index * 128;
        dist = fast_vec_dist(record + 0x30, moby->position);
        if (dist < distance) {
            distance = dist;
            best = record;
        }
    }
    if (!best) return;
    target = g_curve_point_records + *(s32 *)g_mission_state * 128;
    childpos = ((u8 *)vars->childpos) + 0x10;
    qcopy(childpos, best + 0x30);
    FastVecSub(delta, target + 0x30, childpos);
    delta[3] = 0;
    vec_scale_to_length(((u8 *)vars->childpos) + 0xC0, delta, 1.0f);
    FastVecCross(((u8 *)vars->childpos) + 0xD0, ((u8 *)vars->childpos) + 0xC0, up);
    *(s32 *)(((u8 *)vars->childpos) + 0xDC) = 0;
    vec_scale_to_length(((u8 *)vars->childpos) + 0xD0, ((u8 *)vars->childpos) + 0xD0, 1.0f);
    FastVecCross(((u8 *)vars->childpos) + 0xE0, ((u8 *)vars->childpos) + 0xD0, ((u8 *)vars->childpos) + 0xC0);
    *(s32 *)(((u8 *)vars->childpos) + 0xEC) = 0;
    /* Retail keeps the saved position pointer live across these copies. */
    qcopy_nc(vars->unk_260, ((u8 *)vars->childpos) + 0x10);
    qcopy_nc(vars->unk_270, moby->position);
    dist = fast_vec_dist(vars->unk_260, vars->unk_270);
    scale = math_ease_out_quad(dist * 0.001953129889f) * 160.0f;
    vec_scale_to_length(scaled, delta, scale);
    FastVecAdd(vars->point_280, scaled, vars->unk_260);
    math_closest_point_on_segment(closest, vars->unk_260, vars->unk_270, vars->point_280);
    FastVecSub(correction, vars->point_280, closest);
    FastVecScale(correction, correction, -1.0f);
    FastVecAdd(vars->point_280, closest, correction);
    FastVecSub(delta, target + 0x30, vars->unk_270);
    vec_scale_to_length(scaled, delta, scale);
    FastVecAdd(vars->point_290, scaled, vars->unk_270);
    math_closest_point_on_segment(closest, vars->unk_260, vars->unk_270, vars->point_290);
    FastVecSub(correction, vars->point_290, closest);
    FastVecScale(correction, correction, -1.0f);
    FastVecAdd(vars->point_290, closest, correction);
    FastVecSub(delta, vars->unk_260, vars->unk_270);
    vec_scale_to_length(scaled, delta, 8.0f);
    FastVecAdd(vars->unk_270, scaled, vars->unk_270);
    vars->unk_2D4 = 0;
    vars->unk_2D8 = 0.011635531f;
    g_boss_flag_a = 1;
}
