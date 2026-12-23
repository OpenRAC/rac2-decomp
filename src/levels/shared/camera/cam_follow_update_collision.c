#include "common.h"
typedef union { u8 b[0x2600]; s16 h[0x1300]; s32 i[0x980]; } Hero;
extern char g_hero_state[];
typedef struct {
    float pos[4];
    float vel[4];
    char pad20[0x30];
    float aim[4];
    char pad60[0x20];
    float size;
    char pad84[0x10];
    float near[4];
} Cam;
typedef struct {
    float base[4];
    float step[4];
    float mid[4];
    char pad30[0x20];
    float look[4];
    float target[4];
    float o70[4];
    float rate;
    char pad84[0x24];
    float a0;
    char padB4[0x20];
    short o;
} Dummy;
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
#define HERO ((Hero *)D_00189E20)
/* Updates the follow camera each frame: eases its offsets from the hero with spring-dampers,
   then probes up and down along the up axis and moves the eye height so the camera stays clear
   of the ceiling and floor. */
void cam_follow_update_collision(char *camera)
{
    float wanted_height[4], hero_position[4], b[4], height_part[4], flat_part[4], offset[4], ray_start[4], ray_end[4], ceiling_point[4], difference[4];
    float midpoint[4];
    char *vars = *(char **)(camera + 0x70);
    char *follow = vars + 0x60;
    char *rates = vars + 0x160;
    char *wanted_height_part = vars + 0x70;
    char *eye_offset;
    char *view = g_camera_move_state;
    char *pi;
    char *vp;
    float height, clearance, ratio, eye_height, distance;
    hero_copy_vector_to_out(camera, hero_position);
    weapon_update_held_anim_state(camera);
    cam_follow_compute_position(camera, wanted_height);
    qcopy(vars + 0x70, wanted_height);
    qcopy(b, follow);
    eye_offset = vars + 0xC0;
    height = FastVecDot(view + 0x30, eye_offset);
    FastVecScale(height_part, view + 0x30, height);
    FastVecSub(flat_part, eye_offset, height_part);
    *(float *)(follow + 0xF0) = fast_vec_dist(height_part, wanted_height_part);
    height_part[0] = math_step_spring_damper_clamped(vars + 0xE0, height_part[0], *(float *)(follow + 0x10), *(float *)(follow + 0xE4), *(float *)(follow + 0xE8), 0.0f);
    height_part[1] = math_step_spring_damper_clamped(vars + 0xE4, height_part[1], *(float *)(follow + 0x14), *(float *)(follow + 0xE4), *(float *)(follow + 0xE8), 0.0f);
    height_part[2] = math_step_spring_damper_clamped(vars + 0xE8, height_part[2], *(float *)(follow + 0x18), *(float *)(follow + 0xE4), *(float *)(follow + 0xE8), 0.0f);
    flat_part[0] = math_step_spring_damper_clamped(vars + 0xD0, flat_part[0], *(float *)(follow + 0x0), *(float *)(follow + 0xDC), *(float *)(follow + 0xE0), 0.0f);
    flat_part[1] = math_step_spring_damper_clamped(vars + 0xD4, flat_part[1], *(float *)(follow + 0x4), *(float *)(follow + 0xDC), *(float *)(follow + 0xE0), 0.0f);
    flat_part[2] = math_step_spring_damper_clamped(vars + 0xD8, flat_part[2], *(float *)(follow + 0x8), *(float *)(follow + 0xDC), *(float *)(follow + 0xE0), 0.0f);
    FastVecAdd(follow, follow, wanted_height_part);
    FastVecAdd(eye_offset, flat_part, height_part);
    FastVecScale(offset, view + 0x20, *(float *)(follow + 0xB0));
    if (*(u8 *)(follow + 0xD6)) {
        *(short *)(follow + 0xD8) += 1;
        if (*(short *)(follow + 0xEC) < *(short *)(follow + 0xD8))
            *(short *)(follow + 0xD8) = *(short *)(follow + 0xEC);
        ratio = IntToFloat(*(short *)(follow + 0xD8));
        ratio = ratio / IntToFloat(*(short *)(follow + 0xEC));
        lerp_vector(ray_start, follow, eye_offset, ratio);
        FastVecAdd(vars + 0xA0, offset, ray_start);
    } else {
        FastDecTimer(vars + 0x138);
        if (*(short *)(follow + 0xD8) < 0)
            *(short *)(follow + 0xD8) = 0;
        ratio = IntToFloat(*(short *)(follow + 0xD8));
        ratio = ratio / IntToFloat(*(short *)(follow + 0xEC));
        lerp_vector(ray_start, follow, eye_offset, ratio);
        FastVecAdd(vars + 0xA0, offset, ray_start);
    }
    weapon_update_anim_blend(camera, offset);
    if (HERO->b[0x22B4] == 2)
        FastVecScale(offset, view + 0x20, 3.0f);
    else if (HERO->b[0x22B4] == 1)
        FastVecScale(offset, view + 0x20, 0.4f);
    else if (HERO->i[0x8A7] == 0x11)
        qzero(offset);
    else
        FastVecScale(offset, view + 0x20, 0.5f);
    FastVecAdd(ray_start, hero_position, offset);
    FastVecScale(offset, view + 0x20, *(float *)(rates + 0x30));
    FastVecAdd(follow + 0x50, offset, follow);
    {
        char *o = *(char **)(g_follow_camera_object[0] + 0x70);
        clearance = g_cam_collision_base_radius + *(float *)(o + 0x234) * *(float *)(o + 0x22C) * (*(float *)(o + 0x230) - 1.0f);
    }
    /* Probe 20 units up, then 20 units down, for the ceiling and floor. */
    FastVecScale(ray_end, view + 0x20, 20.0f);
    FastVecAdd(ray_end, ray_start, ray_end);
    if (CollLine(ray_start, ray_end, g_cam_collision_line_mask, HERO->i[0x8A4], 0))
        qcopy(ceiling_point, g_hero_l00_position);
    else
        qcopy(ceiling_point, ray_end);
    FastVecScale(ray_end, view + 0x20, 20.0f);
    FastVecSub(ray_end, ray_start, ray_end);
    if (CollLine(ray_start, ray_end, g_cam_collision_line_mask, HERO->i[0x8A4], 0))
        qcopy(ray_end, g_hero_l00_position);
        FastVecSub(difference, ray_end, ceiling_point);
    if (FastVecLength(difference) < 2.0f * clearance) {
        FastVecAdd(midpoint, ceiling_point, ray_end);
        FastVecScale(midpoint, midpoint, 0.5f);
        qcopy(follow + 0x50, midpoint);
        FastVecSub(difference, midpoint, follow);
        follow_camera_set_height(FastVecDot(difference, view + 0x20), 0.006f);
        return;
    }
    FastVecSub(difference, ceiling_point, follow);
    distance = FastVecLength(difference);
    eye_height = *(float *)(rates + 0x30);
    if (distance <= eye_height + clearance) {
        FastVecScale(midpoint, view + 0x20, clearance);
        FastVecSub(midpoint, ceiling_point, midpoint);
        qcopy(follow + 0x50, midpoint);
        FastVecSub(difference, midpoint, follow);
        follow_camera_set_height(FastVecDot(difference, view + 0x20), 0.006f);
        return;
    }
    distance = FastVecDot(follow, view + 0x30);
    if (FastVecDot(ray_end, view + 0x30) < distance)
        qcopy(ray_end, follow);
    FastVecScale(offset, view + 0x20, eye_height);
    FastVecAdd(follow + 0x50, offset, ray_end);
}
