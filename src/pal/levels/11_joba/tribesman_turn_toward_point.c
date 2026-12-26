#include "common.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u8 g_barlow_trigger_started;
extern u8 g_barlow_start_trigger_data;
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern u8 *g_linked_record_table[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_request_l04_queue[];
extern u8 g_camera_l04_position[];
extern f32 fast_vec_dist(void *, void *);
extern f32 IntToFloat(int);
extern f32 math_fabs(f32);
extern u8 g_str_linked_groups_debug_a[];
extern u8 g_str_linked_groups_debug_b[];
extern u8 g_barlow_l04_path_points_a[] __attribute__((sda));
extern u8 g_barlow_l04_path_points_b[] __attribute__((sda));
extern u8 g_barlow_path_points_c[] __attribute__((sda));
extern u8 g_barlow_path_points_d[] __attribute__((sda));
extern u8 g_barlow_path_points_e[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_b[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_d[] __attribute__((sda));
extern u8 g_barlow_path_vectors_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_a[] __attribute__((sda));
extern u8 g_barlow_path_lengths_b[] __attribute__((sda));
extern u8 g_barlow_path_lengths_c[] __attribute__((sda));
extern u8 g_barlow_path_lengths_d[] __attribute__((sda));
extern u8 g_barlow_path_lengths_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_f[] __attribute__((sda));
extern u8 g_barlow_path_lengths_g[] __attribute__((sda));
extern u8 g_barlow_path_starts_a[] __attribute__((sda));
extern u8 g_barlow_path_starts_b[] __attribute__((sda));
extern u8 g_barlow_path_starts_c[] __attribute__((sda));
extern u8 g_barlow_path_starts_d[] __attribute__((sda));
extern u8 g_barlow_path_starts_e[] __attribute__((sda));
extern u8 g_barlow_path_starts_f[] __attribute__((sda));
extern u8 g_barlow_path_starts_g[] __attribute__((sda));
extern u8 g_barlow_path_total_a[] __attribute__((sda));
extern u8 g_barlow_path_total_b[] __attribute__((sda));
extern u8 g_barlow_path_total_c[] __attribute__((sda));
extern u8 g_barlow_path_total_d[] __attribute__((sda));
extern u8 g_barlow_path_total_e[] __attribute__((sda));
extern u8 g_barlow_path_total_f[] __attribute__((sda));
extern u8 g_barlow_path_total_g[] __attribute__((sda));
extern u8 g_barlow_path_vectors_a[];
extern u8 g_barlow_l04_path_vectors_b_2[];
extern u8 g_barlow_path_vectors_c[];
extern u8 g_barlow_l04_path_vectors_d_2[];
extern u8 g_barlow_l04_path_points_a_2[];
extern u8 g_barlow_l04_path_points_b_2[];
extern f32 func_30F468(f32 a, f32 b);
extern f32 func_30FE88(f32 a, f32 b);
extern f32 func_30FE40(f32 a, f32 b);
extern float FastVecLength(void *);
extern void FastVecSub(void *, void *, void *);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *, f32, f32);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);
extern f32 FastDiffRots(f32, f32);
extern float math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern int moby_move_over_ground(void *, void *, void *, f32, f32, f32, f32, int);

/* Walks the object toward a target point while turning to face it. Returns 1 once it has
   arrived or has been stuck too long (PAL: 50 Hz rates). */
int tribesman_turn_toward_point_pal(Moby *object, void *target, f32 desired_heading, f32 speed, f32 stop_distance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frame_speed = 0.0f;
    JobaTribesmanVars *vars = object->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, object->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * 0.0012f;
    if (stop_distance < distance) {
        int collision = vars->node_index;
        angle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &angle, vars->route_nodes, collision, &vars->route_node, &vars->route_next, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], angle, 0.010053098f, 0.005026549f, 0.25132746f, &vars->brake, 0);
        if (FastDiffRots(object->rot[2], angle) < 0.523598849773407f) {
            math_step_value_toward_target(&frame_speed, &vars->walk_speed, distance, acceleration, acceleration, speed * 0.020000001f);
        } else {
            vars->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desired_heading, 0.010053098f, 0.28800002f, 0.25132746f, &vars->brake, 0);
        ApproachValue(&vars->walk_speed, 0.0f, acceleration);
        if (vars->walk_speed == 0.0f && FastDiffRots(object->rot[2], desired_heading) < 0.0872664749622345f) {
            vars->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, object->rot_rows, vars->walk_speed);
    FastVecAdd(destination, displacement, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, 0.523598849773407f, 0))
        vars->stuck_frames += 1;
    if (vars->stuck_frames >= 30) {
        vars->stuck_frames = 0;
        done = 1;
    }
    return done;
}

extern void gfx_update_color_fade_pal(char *object, char *p);
extern int FastDecTimer(char *p);
extern void moby_update_eased_node(char *object, char *p, int kind, float f12, float f13);
extern void value_set_and_smooth_pal(char *object, char *p, int kind, int a3, float f12);

/* re-arms the object's two guard nodes and restarts its measurement window */
void tribesman_rearm_guard_nodes_pal(Moby *object)
{
    JobaTribesmanVars *vars = object->pvars;

    gfx_update_color_fade_pal(object, (char *)vars + 0x50);
    FastDecTimer(&vars->attack_delay);
    FastDecTimer(&vars->info.hit_timer);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    moby_update_eased_node(object, &vars->joint4_turn, 4, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(object, &vars->joint4_turn, 4, 1, 3.5f);
}

