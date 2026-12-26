#include "common.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern Vec4 g_camera_l02_position;
extern struct { Vec4 point, normal; } g_surface_hit;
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
extern void FastVecAdd(void *, void *, void *), vec_clear_128(VecQuad *), vec_set_length_xy(void *, void *, float), vec_scale_to_length(void *, void *, float), reflect_vector(void *, void *, void *), FastVecScale(void *, void *, float);
extern int PulseColor(int, int, float);
/* Updates a path-following enemy through idle, patrol, pursuit and falling states. */
/* Measured field-at-use prefix; no whole resident allocation size is inferred. */
typedef struct { int id; u8 gap[0xC]; Vec4 position; } L02_PathRef;
typedef struct {
    u8 pad0[0x20]; float f20; u16 f24; u8 pad26[0xA]; float f30;
    u8 pad34[0x1C]; float f50, f54, f58, f5c, f60;
    u8 pad64[0x1C]; float f80, f84; int f88, f8c; u8 pad90[0xC]; char *f9c;
    u8 padA0[0xD4]; float f174, f178; u8 pad17C[0x114]; L02_PathRef refs[8]; int f390, f394; u8 pad398[0x1E]; short f3b6;
} L02_PathState;
/* Per-frame update of the path-following enemy (moby class 2492). */
void UpdatePathFollowerAI(Moby *self) {
    PathFollowerAiVars *state = self->pvars;
    char *path;
    Vec4 point;
    int step, pathCount;
    float slope, length;
    if (((u8 *)self)[0x31] && fast_vec_dist(self->position, &g_camera_l02_position) < 24.0f) {
        moby_update_ground_check(self); ((u8 *)self)[0x6F] = 22;
    }
    if (!((u8 *)self)[0x95]) {
        if (self == g_hero.lock_moby) {
            moby_set_state((u8 *)self, 5, 1); qcopy(state->home,self->position);
        } else if (vec_distance_xy(self->position, (Vec4 *)g_hero.motion.pos) < state->max_distance) self->flags |= MOBY_IS_TARGET;
        else self->flags &= ~MOBY_IS_TARGET;
    }
    switch (((u8 *)self)[0x20]) {
    case 0:
        self->scale = self->pclass->scale * g_controller_scale;
        state->info.max_health = 1;
        state->info.health = 1; state->info.aim_height = 1.5f; state->move.arrive_distance = 0.05f;
        state->move.clearance = 0.2f; state->move.radius = 0.825f; state->move.max_step_down = state->move.max_step_up = 0.4f;
        state->move.max_slope = 1.5707964897155762f; state->move.walk_angle = 0.523598849773407f;
        state->move.flags |= 1; state->move.area_path = state->extent; state->move.body_turns[1] = &state->joint_turn;
        state->min_distance = 4; state->max_distance = 12;
        state->route_length = path_build_route_nodes(self, state->goal_node, state->route_nodes, 8);
        ((u8 *)self)[0x20] = 1; ((u8 *)self)[0x30] = 0x80; self->flags |= MOBY_IS_TARGET;
        break;
    case 1:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != math_random_int_below(2)) anim_start_blended(self, math_random_int_below(2), 0, 10);
        if (state->wait_frames < (int)self->state_time) moby_set_state((u8 *)self, 2, -1);
        break;
    case 4:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.002222222276031971f, g_controller_speed_limit_b * 0.016666668f, 0.0034906589426100254f, 0.20943954586982727f);
        }
        enemy_follow_path_toward_point(self, (int)((Vec4 *)&g_hero.motion));
        if (state->move.target_distance < 6) moby_set_state((u8 *)self, 1, -1);
        break;
    case 2:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 4) anim_start_blended(self, 4, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.0011111111380159855f, g_controller_speed_limit_a * 0.016666668f, 0.0008726647356525064f, 0.10471977293491364f);
            path_enemy_pick_patrol_point(self, &state->side_x);
        }
        enemy_follow_path_toward_point(self, (int)&state->side_x);
        if (((u32)state->move.result & 0x80) || self->state_time >= 300) moby_set_state((u8 *)self, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 20);
            moby_set_controller_speed_limits((u8 *)self, 0.003888888983055949f, g_controller_speed_limit_b * 0.016666668f, 0.0034906589426100254f, 0.41887909173965454f);
            path_enemy_pick_patrol_point(self, &state->side_x);
        }
        enemy_follow_path_toward_point(self, (int)&state->side_x);
        if (self->state_time >= 420) moby_set_state((u8 *)self, 1, -1);
        break;
    case 5:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 7) anim_start_blended(self, 7, 0, 10);
            state->refresh_delay = 0;
        }
        slope = FastVecDot(self->rot_rows, state->push_velocity);
        if (slope < -0.033333335f) { if (((u8 *)self)[0x43] != 10) anim_start_blended(self, 10, 0, 10); }
        else if (slope > 0.033333335f) { if (((u8 *)self)[0x43] != 9) anim_start_blended(self, 9, 0, 10); }
        else if (((u8 *)self)[0x43] != 7) anim_start_blended(self, 7, 0, 10);
        moby_start_effect_from_entry((int)self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        pushable_moby_update(self, state->push_velocity, 0.7f, 0.5f, 0.1f, state->extent);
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
        FastVecAdd(self->position, self->position, state->move.velocity);
        state->move.velocity[2] -= g_controller_rotate_rate * 0.00027777778f;
        path_enemy_refresh_timer(self);
        if (IsPointInCuboid(self->position, state->cuboid_index)) {
            length = vec_length_xy(state->move.velocity); if (length > 0.016666668f) length = 0.016666668f;
            vec_set_length_xy(state->move.velocity, state->move.velocity, length);
        }
        qcopy(&point,self->position); point.f[2] += 0.5f;
        if (coll_test_point(&point, 0, 0.5f, self)) {
            qcopy(self->position,&g_surface_hit.point); self->position[2] -= 0.5f;
            vec_scale_to_length(&g_surface_hit.normal, &g_surface_hit.normal, 1);
            if (FastVecDot(&g_surface_hit.normal, state->move.velocity) < 0) {
                reflect_vector(state->move.velocity, state->move.velocity, &g_surface_hit.normal);
                FastVecScale(state->move.velocity, state->move.velocity, 0.5f);
            }
            if (g_surface_hit.normal.f[2] >= 0.95f) {
                self->flags |= MOBY_IS_TARGET; moby_set_state((u8 *)self, 1, 0);
                qzero(state->move.velocity); qcopy(state->home,self->position);
                vec_clear_128((VecQuad *)state->push_velocity);
            }
        }
        break;
    }
    if (((u8 *)self)[0x31]) {
        state->phase = FastAddRotations(state->phase, g_controller_spin_rate * 0.0002908882452175021f);
        self->glow_color = PulseColor(g_pulse_color_pair[0], g_pulse_color_pair[1], state->phase);
    }
    if ((g_frame_l02_counter[0] & 31) == (((int)self >> 8) & 31)) {
        step = state->route_step;
        pathCount = state->route_length;
        path_find_route_node_containing_point((Vec4 *)&g_hero.motion, state->route_nodes, pathCount, &step);
        if (state->route_step < step) {
            path = g_route_polygons[((L02_PathState *)state)->refs[step].id];
            if (fast_vec_dist(path + 0x10, path + ((*(int *)path >> 1) * 16 + 0x10)) > 8) state->route_step = step;
        }
    }
    ++self->state_time;
}
