#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern float math_step_spring_damper_clamped(void *, float, float, float, float, float);
extern int CollLine(void *, void *, int, int, int);
extern int FastDecTimer(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float IntToFloat(int);
extern float FastVecLength(void *);
extern void hero_copy_vector_to_out(void *, void *);
extern void weapon_update_held_anim_state(void *);
extern void cam_follow_compute_position(void *, void *);
extern void weapon_update_anim_blend(void *, void *);
extern void follow_camera_set_height(float, float);
extern float g_cam_collision_base_radius __attribute__((sda));
extern int g_cam_collision_line_mask MACRO_ADDR;
extern char *g_follow_camera_object[];
extern char g_camera_move_state[];
extern char g_hero_l00_position[];
/* Updates the follow camera each frame: eases its offsets from the hero with spring-dampers,
   then probes up and down along the up axis and moves the eye height so the camera stays clear
   of the ceiling and floor. */
void cam_follow_update_collision(Camera *camera)
{
    float wanted_height[4], hero_position[4], b[4], height_part[4], flat_part[4], offset[4], ray_start[4], ray_end[4], ceiling_point[4], difference[4];
    float midpoint[4];
    FollowCameraState *vars = camera->state_buf;
    FollowCameraTarget *follow = &vars->target;
    FollowCameraOrbit *rates = &vars->orbit;
    char *wanted_height_part = vars->target.pos_up;
    char *eye_offset;
    CameraFollow *view = g_camera_move_state;
    char *pi;
    char *vp;
    float height, clearance, ratio, eye_height, distance;
    hero_copy_vector_to_out(camera, hero_position);
    weapon_update_held_anim_state(camera);
    cam_follow_compute_position(camera, wanted_height);
    qcopy(vars->target.pos_up, wanted_height);
    qcopy(b, follow);
    eye_offset = vars->target.eased;
    height = FastVecDot(view->up_target, eye_offset);
    FastVecScale(height_part, view->up_target, height);
    FastVecSub(flat_part, eye_offset, height_part);
    follow->up_gap = fast_vec_dist(height_part, wanted_height_part);
    height_part[0] = math_step_spring_damper_clamped(vars->target.up_vel, height_part[0], follow->pos_up[0], follow->up_stiffness, follow->up_damping, 0.0f);
    height_part[1] = math_step_spring_damper_clamped(&vars->target.up_vel[1], height_part[1], follow->pos_up[1], follow->up_stiffness, follow->up_damping, 0.0f);
    height_part[2] = math_step_spring_damper_clamped(&vars->target.up_vel[2], height_part[2], follow->pos_up[2], follow->up_stiffness, follow->up_damping, 0.0f);
    flat_part[0] = math_step_spring_damper_clamped(vars->target.side_vel, flat_part[0], follow->pos[0], follow->side_stiffness, follow->side_damping, 0.0f);
    flat_part[1] = math_step_spring_damper_clamped(&vars->target.side_vel[1], flat_part[1], follow->pos[1], follow->side_stiffness, follow->side_damping, 0.0f);
    flat_part[2] = math_step_spring_damper_clamped(&vars->target.side_vel[2], flat_part[2], follow->pos[2], follow->side_stiffness, follow->side_damping, 0.0f);
    FastVecAdd(follow, follow, wanted_height_part);
    FastVecAdd(eye_offset, flat_part, height_part);
    FastVecScale(offset, view->up, follow->look_height);
    if (follow->sliding) {
        follow->slide_frames += 1;
        if (follow->slide_frames_max < follow->slide_frames)
            follow->slide_frames = follow->slide_frames_max;
        ratio = IntToFloat(follow->slide_frames);
        ratio = ratio / IntToFloat(follow->slide_frames_max);
        lerp_vector(ray_start, follow, eye_offset, ratio);
        FastVecAdd(vars->target.look, offset, ray_start);
    } else {
        FastDecTimer(&vars->target.slide_frames);
        if (follow->slide_frames < 0)
            follow->slide_frames = 0;
        ratio = IntToFloat(follow->slide_frames);
        ratio = ratio / IntToFloat(follow->slide_frames_max);
        lerp_vector(ray_start, follow, eye_offset, ratio);
        FastVecAdd(vars->target.look, offset, ray_start);
    }
    weapon_update_anim_blend(camera, offset);
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK)
        FastVecScale(offset, view->up, 3.0f);
    else if (g_hero.vehicle_mode == HERO_AS_CLANK)
        FastVecScale(offset, view->up, 0.4f);
    else if (g_hero.state.control_mode == HERO_MODE_SWIM)
        qzero(offset);
    else
        FastVecScale(offset, view->up, 0.5f);
    FastVecAdd(ray_start, hero_position, offset);
    FastVecScale(offset, view->up, rates->height);
    FastVecAdd(follow->origin, offset, follow);
    {
        FollowCameraState *o = *(char **)(g_follow_camera_object[0] + 0x70);
        clearance = g_cam_collision_base_radius + o->collision.probe_scale * o->collision.step_growth * (o->collision.steps - 1.0f);
    }
    /* Probe 20 units up, then 20 units down, for the ceiling and floor. */
    FastVecScale(ray_end, view->up, 20.0f);
    FastVecAdd(ray_end, ray_start, ray_end);
    if (CollLine(ray_start, ray_end, g_cam_collision_line_mask, (s32)g_hero.moby, 0))
        qcopy(ceiling_point, g_hero_l00_position);
    else
        qcopy(ceiling_point, ray_end);
    FastVecScale(ray_end, view->up, 20.0f);
    FastVecSub(ray_end, ray_start, ray_end);
    if (CollLine(ray_start, ray_end, g_cam_collision_line_mask, (s32)g_hero.moby, 0))
        qcopy(ray_end, g_hero_l00_position);
        FastVecSub(difference, ray_end, ceiling_point);
    if (FastVecLength(difference) < 2.0f * clearance) {
        FastVecAdd(midpoint, ceiling_point, ray_end);
        FastVecScale(midpoint, midpoint, 0.5f);
        qcopy(follow->origin, midpoint);
        FastVecSub(difference, midpoint, follow);
        follow_camera_set_height(FastVecDot(difference, view->up), 0.006f);
        return;
    }
    FastVecSub(difference, ceiling_point, follow);
    distance = FastVecLength(difference);
    eye_height = rates->height;
    if (distance <= eye_height + clearance) {
        FastVecScale(midpoint, view->up, clearance);
        FastVecSub(midpoint, ceiling_point, midpoint);
        qcopy(follow->origin, midpoint);
        FastVecSub(difference, midpoint, follow);
        follow_camera_set_height(FastVecDot(difference, view->up), 0.006f);
        return;
    }
    distance = FastVecDot(follow, view->up_target);
    if (FastVecDot(ray_end, view->up_target) < distance)
        qcopy(ray_end, follow);
    FastVecScale(offset, view->up, eye_height);
    FastVecAdd(follow->origin, offset, ray_end);
}
