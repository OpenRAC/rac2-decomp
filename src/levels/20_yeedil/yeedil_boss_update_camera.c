#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/yeedil_boss.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
/* yeedil_boss_update_camera: own unit (-O2 -G8). The parent state block is read into its own block
 * local (st) and p is formed from it before the hero distance call: that extra pseudo copy
 * gives sched1 the retail order (the parent load before the hero-pos loads, base still live). */
#include "structs/moby.h"
#include "structs/hero.h"

extern CameraSystem g_camera_l20;


extern float g_yeedil_camera_small_angle __attribute__((sda));
extern float g_yeedil_camera_angle __attribute__((sda));
extern float g_yeedil_camera_distance __attribute__((sda));
extern float g_yeedil_camera_height __attribute__((sda));
extern float g_yeedil_camera_aim_offset __attribute__((sda));

extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);

/* Turns the fight camera a little each frame so it keeps the enemy in view relative to the hero. */
void yeedil_boss_update_camera(Moby *moby)
{
    char *cursor = moby;
    CameraSystem *base = &g_camera_l20;
    YeedilBossVars *vars;
    float *p;
    float angle_to_hero, hero_heading, angle_diff, heading_x;

    if (*(short *)((char *)base->current + 0x86) != 0) {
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
        char *st = *(char **)((char *)base->current + 0x70);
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
    math_approach_target_with_direction_mode((char *)&angle_diff, 0.0f, (u8 *)vars + 0x17F0, g_yeedil_camera_small_angle * DEG_PER_SEC_SQ(1), g_yeedil_camera_small_angle * DEG_PER_SEC_SQ(1), g_yeedil_camera_angle * DEG_PER_SEC(1), 0);
    *(float *)(cursor + 0x1C) = 1.0f;
    *(float *)(cursor + 0x14) = -vars->unk_17F0;
}
