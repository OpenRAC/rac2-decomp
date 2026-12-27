#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern CameraSystem g_camera_l20;
extern float g_yeedil_camera_small_angle __attribute__((sda));
extern float g_yeedil_camera_angle __attribute__((sda));
extern float g_yeedil_camera_distance __attribute__((sda));
extern float g_yeedil_camera_height __attribute__((sda));
extern float g_yeedil_camera_aim_offset __attribute__((sda));
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);

/* Turns the fight camera a little each frame so it keeps the enemy in view relative to the hero. (PAL) */
void yeedil_boss_update_camera_pal(Moby *moby)
{
    char *work = moby;
    CameraSystem *hero_extra = &g_camera_l20;
    char *vars;
    float *dir_vec;
    float hero_angle, dir_angle, angle_diff, dir_x;

    if (*(short *)((char *)hero_extra->current + 0x86) != 0) {
        return;
    }
    follow_camera_set_distance(0, g_yeedil_camera_distance, 0.003f);
    follow_camera_set_height(g_yeedil_camera_height, 0.003f);
    follow_camera_set_look_height(0, g_yeedil_camera_aim_offset, 0.005f);
    if (*(unsigned char *)(work + 0x95) == 4 ||
        *(unsigned char *)(work + 0x95) == 2) {
        return;
    }
    vars = *(char **)(work + 0x68);
    {
        char *cam_vars = *(char **)((char *)hero_extra->current + 0x70);
        work = cam_vars;
        dir_vec = (float *)(cam_vars + 0x160);
    }
    hero_angle = fast_arc_tan(moby->position[0] - g_hero.motion.pos[0],
                      moby->position[1] - g_hero.motion.pos[1]);
    dir_x = dir_vec[0];
    work += 0x1C0;
    dir_angle = fast_arc_tan(dir_x, dir_vec[1]);
    dir_angle = FastAddRotations(dir_angle, PI);
    angle_diff = fast_subtract_rotations(hero_angle, dir_angle);
    math_approach_target_with_direction_mode((char *)&angle_diff, 0.0f,
                   g_yeedil_camera_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                   g_yeedil_camera_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                   g_yeedil_camera_angle * PAL_SPEED(DEG_PER_SEC(1)), vars + 0x17F0, 0);
    *(float *)(work + 0x1C) = 1.0f;
    *(float *)(work + 0x14) = -*(float *)(vars + 0x17F0);
}
