#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"


#include "pvars/path_follower_ai.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CameraSystem g_camera_l02;
extern struct { Vec4 point, normal; } g_coll_hit_point_l02;
extern LevelPath *g_paths_l02[];
extern float g_controller_scale __attribute__((sda)), g_controller_rotate_rate __attribute__((sda)), g_controller_speed_limit_a __attribute__((sda));
extern float g_controller_speed_limit_b __attribute__((sda)), g_controller_spin_rate __attribute__((sda));
extern int g_pulse_color_pair[2];
extern int g_level_frame_count_l02[] MACRO_ADDR;
extern void anim_start_blended_pal(char *, int, int, int);
extern int enemy_follow_path_toward_point_pal(char *, int), coll_test_point(void *, int, float, void *);
extern void path_enemy_pick_patrol_point(char *, void *), path_enemy_refresh_timer_pal(char *);
extern void pushable_moby_update_pal(char *, void *, float, float, float, int);
typedef struct { int id; u8 gap[0xC]; Vec4 position; } L02_PathRef;
typedef struct {
    u8 pad0[0x20]; float f20; u16 f24; u8 pad26[0xA]; float f30;
    u8 pad34[0x1C]; float f50, f54, f58, f5c, f60;
    u8 pad64[0x1C]; float f80, f84; int f88, f8c; u8 pad90[0xC]; char *f9c;
    u8 padA0[0xD4]; float f174, f178; u8 pad17C[0x114]; L02_PathRef refs[8]; int f390, f394; u8 pad398[0x1E]; short f3b6;
} L02_PathState;

/* Per-frame update of the path-following enemy (moby class 2492) (PAL: 50 Hz timings). */
void UpdatePathFollowerAI_pal(Moby *self) {
    PathFollowerAiVars *state = self->pvars;
    LevelPath *path;
    Vec4 point;
    int step, path_count;
    float slope, length;
    if (((u8 *)self)[0x31] && fast_vec_dist(self->position, g_camera_l02.pos) < 24.0f) {
        moby_update_ground_check(self); ((u8 *)self)[0x6F] = 22;
    }
    if (!((u8 *)self)[0x95]) {
        if (self == g_hero.lock_moby) {
            moby_set_state(self, 5, 1); qcopy(state->home,self->position);
        } else if (vec_distance_xy(self->position, g_hero.motion.pos) < state->max_distance) self->flags |= MOBY_IS_TARGET;
        else self->flags &= ~MOBY_IS_TARGET;
    }
    switch (((u8 *)self)[0x20]) {
    case 0:
        self->scale = self->pclass->scale * g_controller_scale;
        state->info.max_health = 1;
        state->info.health = 1; state->info.aim_height = 1.5f; state->move.arrive_distance = 0.05f;
        state->move.clearance = 0.2f; state->move.radius = 0.825f; state->move.max_step_down = state->move.max_step_up = 0.4f;
        state->move.max_slope = DEG(90); state->move.walk_angle = DEG(30);
        state->move.flags |= 1; state->move.area_path = state->extent; state->move.body_turns[1] = &state->joint_turn;
        state->min_distance = 4; state->max_distance = 12;
        state->route_length = path_build_route_nodes(self, state->goal_node, state->route_nodes, 8);
        ((u8 *)self)[0x20] = 1; ((u8 *)self)[0x30] = 0x80; self->flags |= MOBY_IS_TARGET;
        break;
    case 1:
        if (flag_set_first_pending(self) && ((u8 *)self)[0x43] != math_random_int_below(2)) anim_start_blended_pal(self, math_random_int_below(2), 0, 8);
        if (state->wait_frames < (int)self->state_time) moby_set_state(self, 2, -1);
        break;
    case 4:
        if (flag_set_first_pending(self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended_pal(self, 5, 0, 17);
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), g_controller_speed_limit_b * PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
        }
        enemy_follow_path_toward_point_pal(self, (int)g_hero.motion.pos);
        if (state->move.target_distance < 6) moby_set_state(self, 1, -1);
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            if (((u8 *)self)[0x43] != 4) anim_start_blended_pal(self, 4, 0, 17);
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(4)), g_controller_speed_limit_a * PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(3)), PAL_SPEED(PER_SEC(DEG(360))));
            path_enemy_pick_patrol_point(self, &state->side_x);
        }
        enemy_follow_path_toward_point_pal(self, (int)&state->side_x);
        if (((u32)state->move.result & 0x80) || self->state_time >= 250) moby_set_state(self, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended_pal(self, 5, 0, 17);
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(14)), g_controller_speed_limit_b * PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            path_enemy_pick_patrol_point(self, &state->side_x);
        }
        enemy_follow_path_toward_point_pal(self, (int)&state->side_x);
        if (self->state_time >= 350) moby_set_state(self, 1, -1);
        break;
    case 5:
        if (flag_set_first_pending(self)) {
            if (((u8 *)self)[0x43] != 7) anim_start_blended_pal(self, 7, 0, 8);
            state->refresh_delay = 0;
        }
        slope = FastVecDot(self->rot_rows, state->push_velocity);
        if (slope < -PAL_SPEED(PER_SEC(2))) { if (((u8 *)self)[0x43] != 10) anim_start_blended_pal(self, 10, 0, 8); }
        else if (slope > PAL_SPEED(PER_SEC(2))) { if (((u8 *)self)[0x43] != 9) anim_start_blended_pal(self, 9, 0, 8); }
        else if (((u8 *)self)[0x43] != 7) anim_start_blended_pal(self, 7, 0, 8);
        moby_start_effect_from_entry((int)self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        pushable_moby_update_pal(self, state->push_velocity, 0.7f, 0.5f, 0.1f, state->extent);
        path_enemy_refresh_timer_pal(self);
        if (flag_is_third_pending_set(self)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (self != g_hero.lock_moby) moby_set_state(self, 3, 0);
        break;
    case 6:
        if (flag_set_first_pending(self) && ((u8 *)self)[0x43] != 13) anim_start_blended_pal(self, 13, 0, 8);
        moby_start_effect_from_entry((int)self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        path_enemy_refresh_timer_pal(self);
        break;
    case 7:
        FastVecAdd(self->position, self->position, state->move.velocity);
        state->move.velocity[2] -= g_controller_rotate_rate * PAL_ACCEL(PER_SEC_SQ(1));
        path_enemy_refresh_timer_pal(self);
        if (IsPointInCuboid(self->position, state->cuboid_index)) {
            length = vec_length_xy(state->move.velocity); if (length > PAL_SPEED(PER_SEC(1))) length = PAL_SPEED(PER_SEC(1));
            vec_set_length_xy(state->move.velocity, state->move.velocity, length);
        }
        qcopy(&point,self->position); point.f[2] += 0.5f;
        if (coll_test_point(&point, 0, 0.5f, self)) {
            qcopy(self->position,&g_coll_hit_point_l02.point); self->position[2] -= 0.5f;
            vec_scale_to_length(&g_coll_hit_point_l02.normal, &g_coll_hit_point_l02.normal, 1);
            if (FastVecDot(&g_coll_hit_point_l02.normal, state->move.velocity) < 0) {
                reflect_vector(state->move.velocity, state->move.velocity, &g_coll_hit_point_l02.normal);
                FastVecScale(state->move.velocity, state->move.velocity, 0.5f);
            }
            if (g_coll_hit_point_l02.normal.f[2] >= 0.95f) {
                self->flags |= MOBY_IS_TARGET; moby_set_state(self, 1, 0);
                qzero(state->move.velocity); qcopy(state->home,self->position);
                vec_clear_128((VecQuad *)state->push_velocity);
            }
        }
        break;
    }
    if (((u8 *)self)[0x31]) {
        state->phase = FastAddRotations(state->phase, g_controller_spin_rate * PAL_SPEED(DEG_PER_SEC(1)));
        self->glow_color = PulseColor(g_pulse_color_pair[0], g_pulse_color_pair[1], state->phase);
    }
    if ((g_level_frame_count_l02[0] & 31) == (((int)self >> 8) & 31)) {
        step = state->route_step;
        path_count = state->route_length;
        path_find_route_node_containing_point(g_hero.motion.pos, state->route_nodes, path_count, &step);
        if (state->route_step < step) {
            path = (char *)g_paths_l02[((L02_PathState *)state)->refs[step].id];
            if (fast_vec_dist((char *)path->points, (char *)&path->points[(path->count >> 1)]) > 8) state->route_step = step;
        }
    }
    ++self->state_time;
}
