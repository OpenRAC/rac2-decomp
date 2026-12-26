#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"
extern s32 g_hero_frozen_flag MACRO_ADDR;
typedef struct {
    u8 reserved000[0x80];
    float position[4];
    u8 reserved090[0x1D00];
    float position_history[32][4];
    u8 reserved1F90[0x3AC];
    float heading_history[32];
    s32 heading_index, heading_count, position_index, position_count;
} HeroHistory;
extern PadState g_pad_state;
extern void hero_reset_speeds_and_vectors(void);
extern s32 FastDecTimer(void *);
extern s32 hero_get_movement_mode_pal(void);
extern float hero_get_stick_magnitude(void);
extern float vec_length_xy(void *);
extern void hero_l18_update_state_machine_pal(void);
extern void euler_to_matrix(void *, void *);
extern void set_identity_matrix(void *);
extern void matrix_from_basis_rows(void *, void *);
extern void hero_l18_update_speed_targets_pal(void);
extern void hero_probe_ground_and_ledge_pal(void);
extern void hero_update_timers_reach_pal(void);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern s32 GetCollHitMaterial(void);

/* func_L18_002C4000 is defined in L18_002C4000-hero.c. */

/* func_L18_002C41F0 is defined in L18_002C4000-g8.c (this unit has $gp access for it). */

/* func_L18_002CFD68 is defined in L18_002CFD68-qcopy.c. */

/* func_L18_002CFF48 is defined in L18_002CFD68-qcopy.c. */

/* Runs once per frame for the hero: reads the controller, saves the hero position and heading history, and updates the hero movement. */
void hero_update_frame_input_pal(void)
{
    Hero *base;
    u8 *snapshot;
    u8 *positions;
    s32 index;
    s32 active = g_hero_frozen_flag;
    if (active) {
        hero_reset_speeds_and_vectors();
        return;
    }
    snapshot = (char *)&g_hero + 0x2030;
    qcopy(snapshot, snapshot - 0x1FB0);
    if (g_pad_state.held & (PAD_L2 | PAD_R2)) {
        u8 *hero = snapshot - 0x2030;
        if (*(s16 *)(hero + 0x1454) < 1) *(s16 *)(hero + 0x1454) = 1;
    } else FastDecTimer(snapshot - 0xBDC);
    base = &g_hero;
    if (base->state.current == 16) base->locked_on = 0;
    base->gravity_mode = hero_get_movement_mode_pal();
    base->stick_x = g_pad_state.analog[2];
    base->stick_y = g_pad_state.analog[3];
    *(s32 *)&base->moby_ahead = 0;
    base->raw_stick_magnitude = hero_get_stick_magnitude();
    if (vec_length_xy(&base->stick_x) < 0.25f) {
        /* horizontal and vertical start as the left and down bits. */
        s32 right = (g_pad_state.raw_held >> 13) & 1;
        s32 horizontal = (g_pad_state.raw_held >> 15) & 1;
        s32 up = (g_pad_state.raw_held >> 14) & 1;
        s32 vertical = (g_pad_state.raw_held >> 12) & 1;
        horizontal = right - horizontal;
        vertical = up - vertical;
        base->stick_x = (float)horizontal;
        base->stick_y = (float)vertical;
    }
    base->stick_magnitude = hero_get_stick_magnitude();
    hero_l18_update_state_machine_pal();
    ((HeroHistory *)base)->heading_history[((HeroHistory *)base)->heading_index] = base->motion.rot[2];
    *(s32 *)((u8 *)base + 0x23BC) = (*(s32 *)((u8 *)base + 0x23BC) + 1) % 32;
    if (++*(s32 *)((u8 *)base + 0x23C0) > 32) *(s32 *)((u8 *)base + 0x23C0) = 32;
    index = base->pos_history_index;
    positions = ((u8 *)base->pos_history);
    qcopy_nc(positions + index * 16, (((u8 *)base->motion.pos)));
    base->pos_history_index = (index + 1) % 32;
    if (++base->pos_history_count > 32) base->pos_history_count = 32;
    euler_to_matrix(base, base->motion.rot);
    set_identity_matrix(base->inv_rot_matrix);
    matrix_from_basis_rows(base->inv_rot_matrix, base);
    hero_l18_update_speed_targets_pal();
    hero_probe_ground_and_ledge_pal();
    hero_update_timers_reach_pal();
}


extern s32 hero_get_movement_mode(void);
extern CollisionHit g_hero_ground_hit;
extern float cam_get_view_space_vector_length(void *);
extern void hero_build_relative_point(float *, float, float, float, s32);
extern void vec_scale_to_length(void *, void *, float);
extern void cam_set_view_space_height(float *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float cam_get_view_space_angle(void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(void *a0, void *a1, float f12);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern void vec_scale_to_length(void *a0, void *a1, float f12);
extern void FastVecAdd(void *a0, void *a1, void *a2);

/* Stops the hero's velocity from pushing into a wall in front of it. */
void ClipHeroVelocityAtWall_pal(s32 force)
{
    float start[4], end[4], lower_start[4], lower_end[4];
    float height, reach, angle, dot;
    s32 material;
    if (cam_get_view_space_vector_length((char *)&g_hero + 0xF0) < 0.002f) return;
    /* Each block forms its own hero pointer; retail keeps only the %hi part across calls. */
    {
        Hero *hero = &g_hero;
        height = 0.37f;
        reach = 0.5f;
        if ((u32)(hero->state.control_mode - 17) < 2) {
            height = 0.0f;
            reach = 0.7f;
        } else if (hero->vehicle_mode == 4) height = 0.35f;
    }
    hero_build_relative_point(start, 0.0f, 0.0f, height, 1);
    hero_build_relative_point(lower_start, 0.0f, 0.0f, height * 0.3f, 1);
    if (force || vec_length_xy((char *)&g_hero + 0xF0) < 0.01f) {
        vec_scale_to_length(end, &g_hero, reach);
        vec_scale_to_length(lower_end, &g_hero, reach * 1.4f);
    } else {
        cam_set_view_space_height(end, g_hero.motion.velocity, 0.0f);
        vec_scale_to_length(end, end, reach);
        FastVecScale(lower_end, end, 1.4f);
    }
    FastVecAdd(end, end, start);
    material = -1;
    FastVecAdd(lower_end, lower_end, lower_start);
    {
        Hero *hero = &g_hero;
        if (CollLine(lower_start, lower_end, 2, hero->moby, 0) && g_hero_ground_hit.surface > 0) material = GetCollHitMaterial();
    }
    angle = 0.0f;
    {
        Hero *hero = &g_hero;
        if (CollLine(start, end, 2, hero->moby, 0) && g_hero_ground_hit.surface > 0) angle = cam_get_view_space_angle(g_hero_ground_hit.normal.f);
    }
    if (angle >= 0.8726647f || material == 8 || material == 12) {
        Hero *hero = &g_hero;
        *(s32 *)&hero->moby_ahead = g_hero_ground_hit.moby;
        cam_set_view_space_height(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, 0.0f);
        vec_scale_to_length(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, 1.0f);
        dot = FastVecDot(g_hero_ground_hit.normal.f, hero->motion.velocity);
        if (dot < 0.0f) {
            FastVecScale(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, -dot);
            FastVecAdd(hero->motion.velocity, hero->motion.velocity, g_hero_ground_hit.normal.f);
        }
    }
}

