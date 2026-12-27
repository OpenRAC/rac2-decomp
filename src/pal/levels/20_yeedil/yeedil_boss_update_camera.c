#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"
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
    char *cursor = moby;
    CameraSystem *base = &g_camera_l20;
    YeedilBossVars *vars;
    float *p;
    float angle_to_hero, hero_heading, angle_diff, heading_x;

    if (base->current->id != 0) {
        return;
    }
    follow_camera_set_distance(0, g_yeedil_camera_distance, 0.003f);
    follow_camera_set_height(g_yeedil_camera_height, 0.003f);
    follow_camera_set_look_height(0, g_yeedil_camera_aim_offset, 0.005f);
    if (*(unsigned char *)(cursor + 0x95) == 4 ||
        *(unsigned char *)(cursor + 0x95) == 2) {
        return;
    }
    vars = *(char **)(cursor + 0x68);
    {
        char *st = base->current->state_buf;
        cursor = st;
        p = (float *)(st + 0x160);
    }
    angle_to_hero = fast_arc_tan(moby->position[0] - g_hero.motion.pos[0],
                      moby->position[1] - g_hero.motion.pos[1]);
    heading_x = p[0];
    cursor += 0x1C0;
    hero_heading = fast_arc_tan(heading_x, p[1]);
    hero_heading = FastAddRotations(hero_heading, PI);
    angle_diff = fast_subtract_rotations(angle_to_hero, hero_heading);
    math_approach_target_with_direction_mode(&angle_diff, 0.0f,
                   g_yeedil_camera_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                   g_yeedil_camera_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                   g_yeedil_camera_angle * PAL_SPEED(DEG_PER_SEC(1)), &vars->unk_17F0, 0);
    *(float *)(cursor + 0x1C) = 1.0f;
    *(float *)(cursor + 0x14) = -vars->unk_17F0;
}
