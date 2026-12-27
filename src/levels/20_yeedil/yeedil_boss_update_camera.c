#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/yeedil_boss.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
/* turn is formed from follow only after the hero heading is asked for: that gives the order of the game's code. */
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
    FollowCameraState *follow;
    FollowCameraTurn *turn;
    CameraSystem *base = &g_camera_l20;
    YeedilBossVars *vars;
    float *offset;
    float angle_to_hero, hero_heading, angle_diff, heading_x;

    if (base->current->id != 0) {
        return;
    }
    follow_camera_set_distance(0, g_yeedil_camera_distance, 0.003f);
    follow_camera_set_height(g_yeedil_camera_height, 0.003f);
    follow_camera_set_look_height(0, g_yeedil_camera_aim_offset, 0.005f);
    if (moby->behavior == 4 ||
        moby->behavior == 2) {
        return;
    }
    vars = moby->pvars;
    follow = base->current->state_buf;
    offset = follow->orbit.offset;
    angle_to_hero = fast_arc_tan(moby->position[0] - g_hero.motion.pos[0],
                      moby->position[1] - g_hero.motion.pos[1]);
    heading_x = offset[0];
    turn = &follow->turn;
    hero_heading = fast_arc_tan(heading_x, offset[1]);
    hero_heading = FastAddRotations(hero_heading, PI);
    angle_diff = fast_subtract_rotations(angle_to_hero, hero_heading);
    math_approach_target_with_direction_mode(&angle_diff, 0.0f, &vars->camera_turn_speed, g_yeedil_camera_small_angle * DEG_PER_SEC_SQ(1), g_yeedil_camera_small_angle * DEG_PER_SEC_SQ(1), g_yeedil_camera_angle * DEG_PER_SEC(1), 0);
    turn->auto_yaw = 1.0f;
    turn->yaw_speed = -vars->camera_turn_speed;
}
