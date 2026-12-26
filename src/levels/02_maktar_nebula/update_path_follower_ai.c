#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePathFollowerAIVars {
    /* 0x00 */ u8 pad_00[0xE4];
    /* 0xE4 */ u32 unk_E4;
    /* 0xE8 */ u8 pad_E8[0x8];
    /* 0xF0 */ f32 unk_F0[4];
    /* 0x100 */ u8 pad_100[0x1C];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x20];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ u8 pad_160[0x18];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x214];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 extent;
    /* 0x398 */ s32 cuboid_index;
    /* 0x39C */ u8 pad_39C[0x14];
    /* 0x3B0 */ f32 phase;
    /* 0x3B4 */ s16 unk_3B4;
    /* 0x3B6 */ s16 unk_3B6;
    /* 0x3B8 */ u8 pad_3B8[0x8];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
} UpdatePathFollowerAIVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad quad; float f[4]; } Vector;

extern Vector g_camera_l02_position;
extern struct { Vector point, normal; } g_surface_hit;
extern char *g_route_polygons[];
extern float g_controller_scale __attribute__((sda)), g_controller_rotate_rate __attribute__((sda)), g_controller_speed_limit_a __attribute__((sda));
extern float g_controller_speed_limit_b __attribute__((sda)), g_controller_spin_rate __attribute__((sda));
extern int g_pulse_color_pair[2];
extern int g_frame_l02_counter[] MACRO_ADDR;
extern float fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), FastVecDot(void *, void *), vec_length_xy(void *), fast_arc_tan(float, float), FastAddRotations(float, float);
extern void moby_update_ground_check(char *), moby_set_state(u8 *, int, int), anim_start_blended(char *, int, int, int);
extern int flag_set_first_pending(u8 *), flag_is_third_pending_set(u8 *), math_random_int_below(int), moby_start_effect_from_entry(int, float);
extern int path_build_route_nodes(void *, int, void *, int), path_find_route_node_containing_point(void *, void *, int, int *), enemy_follow_path_toward_point(char *, int), IsPointInCuboid(void *, int), coll_test_point(void *, int, float, void *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void path_enemy_pick_patrol_point(char *, void *), path_enemy_refresh_timer(char *);
extern void pushable_moby_update(char *, void *, float, float, float, int);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(Quad *), vec_set_length_xy(void *, void *, float), vec_scale_to_length(void *, void *, float), reflect_vector(void *, void *, void *), FastVecScale(void *, void *, float);
extern int PulseColor(int, int, float);
/* Updates a path-following enemy through idle, patrol, pursuit and falling states. */
/* Measured field-at-use prefix; no whole resident allocation size is inferred. */
typedef struct { int id; u8 gap[0xC]; Vector position; } L02_PathRef;
typedef struct {
    u8 pad0[0x20]; float f20; u16 f24; u8 pad26[0xA]; float f30;
    u8 pad34[0x1C]; float f50, f54, f58, f5c, f60;
    u8 pad64[0x1C]; float f80, f84; int f88, f8c; u8 pad90[0xC]; char *f9c;
    u8 padA0[0xD4]; float f174, f178; u8 pad17C[0x114]; L02_PathRef refs[8]; int f390, f394; u8 pad398[0x1E]; short f3b6;
} L02_PathState;
/* Per-frame update of the path-following enemy (moby class 2492). */
void UpdatePathFollowerAI(Moby *self) {
    UpdatePathFollowerAIVars *state = self->pvars;
    char *path;
    Vector point;
    int step, pathCount;
    float slope, length;
    if (((u8 *)self)[0x31] && fast_vec_dist(self->position, &g_camera_l02_position) < 24.0f) {
        moby_update_ground_check(self); ((u8 *)self)[0x6F] = 22;
    }
    if (!((u8 *)self)[0x95]) {
        if (self == g_hero.lock_moby) {
            moby_set_state((u8 *)self, 5, 1); qcopy(state->unk_150,self->position);
        } else if (vec_distance_xy(self->position, (Vector *)g_hero.motion.pos) < state->unk_178) self->flags |= MOBY_IS_TARGET;
        else self->flags &= ~MOBY_IS_TARGET;
    }
    switch (((u8 *)self)[0x20]) {
    case 0:
        self->scale = self->pclass->scale * g_controller_scale;
        *(u16 *)((char *)state + 0x24) = 1;
        *(float *)((char *)state + 0x20) = 1; *(float *)((char *)state + 0x30) = 1.5f; *(float *)((char *)state + 0x84) = 0.05f;
        *(float *)((char *)state + 0x54) = 0.2f; *(float *)((char *)state + 0x50) = 0.825f; *(float *)((char *)state + 0x5C) = *(float *)((char *)state + 0x58) = 0.4f;
        *(float *)((char *)state + 0x60) = 1.5707964897155762f; *(float *)((char *)state + 0x80) = 0.523598849773407f;
        *(int *)((char *)state + 0x88) |= 1; *(int *)((char *)state + 0x8C) = state->extent; *(char * *)((char *)state + 0x9C) = (char *)state + 0x190;
        *(float *)((char *)state + 0x174) = 4; state->unk_178 = 12;
        state->unk_3B6 = path_build_route_nodes(self, state->unk_390, (char *)state + 0x290, 8);
        ((u8 *)self)[0x20] = 1; ((u8 *)self)[0x30] = 0x80; self->flags |= MOBY_IS_TARGET;
        break;
    case 1:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != math_random_int_below(2)) anim_start_blended(self, math_random_int_below(2), 0, 10);
        if (state->unk_3C0 < (int)self->state_time) moby_set_state((u8 *)self, 2, -1);
        break;
    case 4:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.002222222276031971f, g_controller_speed_limit_b * 0.016666668f, 0.0034906589426100254f, 0.20943954586982727f);
        }
        enemy_follow_path_toward_point(self, (int)((Vector *)&g_hero.motion));
        if (state->unk_11C < 6) moby_set_state((u8 *)self, 1, -1);
        break;
    case 2:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 4) anim_start_blended(self, 4, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.0011111111380159855f, g_controller_speed_limit_a * 0.016666668f, 0.0008726647356525064f, 0.10471977293491364f);
            path_enemy_pick_patrol_point(self, (char *)state + 0x3A0);
        }
        enemy_follow_path_toward_point(self, (int)((char *)state + 0x3A0));
        if ((state->unk_E4 & 0x80) || self->state_time >= 300) moby_set_state((u8 *)self, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.003888888983055949f, g_controller_speed_limit_b * 0.016666668f, 0.0034906589426100254f, 0.41887909173965454f);
            path_enemy_pick_patrol_point(self, (char *)state + 0x3A0);
        }
        enemy_follow_path_toward_point(self, (int)((char *)state + 0x3A0));
        if (self->state_time >= 420) moby_set_state((u8 *)self, 1, -1);
        break;
    case 5:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 7) anim_start_blended(self, 7, 0, 10);
            state->unk_3B4 = 0;
        }
        slope = FastVecDot(self->rot_rows, state->unk_140);
        if (slope < -0.033333335f) { if (((u8 *)self)[0x43] != 10) anim_start_blended(self, 10, 0, 10); }
        else if (slope > 0.033333335f) { if (((u8 *)self)[0x43] != 9) anim_start_blended(self, 9, 0, 10); }
        else if (((u8 *)self)[0x43] != 7) anim_start_blended(self, 7, 0, 10);
        moby_start_effect_from_entry((int)self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        pushable_moby_update(self, state->unk_140, 0.7f, 0.5f, 0.1f, state->extent);
        path_enemy_refresh_timer(self);
        if (flag_is_third_pending_set((u8 *)self)) {
            moby_set_state((u8 *)self, 6, -1);
            break;
        }
        if (self != g_hero.lock_moby) moby_set_state((u8 *)self, 3, 0);
        break;
    case 6:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 13) anim_start_blended(self, 13, 0, 10);
        moby_start_effect_from_entry((int)self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        path_enemy_refresh_timer(self);
        break;
    case 7:
        FastVecAdd(self->position, self->position, state->unk_F0);
        state->unk_F0[2] -= g_controller_rotate_rate * 0.00027777778f;
        path_enemy_refresh_timer(self);
        if (IsPointInCuboid(self->position, state->cuboid_index)) {
            length = vec_length_xy(state->unk_F0); if (length > 0.016666668f) length = 0.016666668f;
            vec_set_length_xy(state->unk_F0, state->unk_F0, length);
        }
        qcopy(&point,self->position); point.f[2] += 0.5f;
        if (coll_test_point(&point, 0, 0.5f, self)) {
            qcopy(self->position,&g_surface_hit.point); self->position[2] -= 0.5f;
            vec_scale_to_length(&g_surface_hit.normal, &g_surface_hit.normal, 1);
            if (FastVecDot(&g_surface_hit.normal, state->unk_F0) < 0) {
                reflect_vector(state->unk_F0, state->unk_F0, &g_surface_hit.normal);
                FastVecScale(state->unk_F0, state->unk_F0, 0.5f);
            }
            if (g_surface_hit.normal.f[2] >= 0.95f) {
                self->flags |= MOBY_IS_TARGET; moby_set_state((u8 *)self, 1, 0);
                qzero(state->unk_F0); qcopy(state->unk_150,self->position);
                vec_clear_128((Quad *)state->unk_140);
            }
        }
        break;
    }
    if (((u8 *)self)[0x31]) {
        state->phase = FastAddRotations(state->phase, g_controller_spin_rate * 0.0002908882452175021f);
        self->glow_color = PulseColor(g_pulse_color_pair[0], g_pulse_color_pair[1], state->phase);
    }
    if ((g_frame_l02_counter[0] & 31) == (((int)self >> 8) & 31)) {
        step = state->unk_3C4;
        pathCount = state->unk_3B6;
        path_find_route_node_containing_point((Vector *)&g_hero.motion, (char *)state + 0x290, pathCount, &step);
        if (state->unk_3C4 < step) {
            path = g_route_polygons[((L02_PathState *)state)->refs[step].id];
            if (fast_vec_dist(path + 0x10, path + ((*(int *)path >> 1) * 16 + 0x10)) > 8) state->unk_3C4 = step;
        }
    }
    ++self->state_time;
}
