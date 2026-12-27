#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"


extern float g_look_rate_scale_a __attribute__((sda));

extern float g_look_sensitivity_a __attribute__((sda));

/* Gives the camera values for hero states 98 to 100 and 17. Returns 1 if it filled them in, otherwise 0. */
int hero_get_camera_params(float *height_out, float *pitch_out, float *yaw_out)
{
    int hero_state = g_hero.state.current;

    if (hero_state >= 98 && hero_state <= 100) {
        if (height_out) *height_out = g_hero.target_pose[3];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * DEG_PER_SEC_SQ(1);
        if (yaw_out) *yaw_out = g_look_sensitivity_a * DEG_PER_SEC(1);
        return 1;
    }
    if (hero_state == HERO_STATE_WALL_JUMP) {
        if (height_out) *height_out = g_hero.motion.rot[2];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * DEG_PER_SEC_SQ(3);
        if (yaw_out) *yaw_out = g_look_sensitivity_a * DEG_PER_SEC(3);
        return 1;
    }
    return 0;
}

extern CameraSystem g_camera_l00;
/* Eases the camera height behind the hero and copies the hero camera data into the level camera block. */
void hero_update_camera_block(void) {
    char *camera_block;
    float target_height;
    if (g_hero.view_height == 0.0f) g_hero.view_height = 1.5f;
    target_height = 1.5f;
    if (g_hero.state.current == HERO_STATE_CROUCH) target_height = 0.75f;
    math_step_value_toward_target(&g_hero.view_height, &g_hero.view_height_vel, target_height, PER_SEC_SQ(16), PER_SEC_SQ(16), PER_SEC(32));
    vec_scale_to_length(g_hero.view_pos, &g_hero.rot_matrix[8], g_hero.view_height);
    FastVecAdd(g_hero.view_pos, g_hero.view_pos, &g_hero.motion);
    if (g_hero.state.control_mode == HERO_MODE_QUICKSAND || g_hero.state.current == HERO_STATE_QUICKSAND_JUMP) {
        float min_height = g_hero.sink_surface_z + 0.75f;
        if (g_hero.view_pos[2] < min_height) g_hero.view_pos[2] = min_height;
    }
    camera_block = (char *)g_camera_l00.pos;
    qcopy(camera_block, g_hero.view_pos);
    qcopy(camera_block + 0x230, g_hero.view_dir);
    FastVecCross(camera_block + 0x240, camera_block + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
    vec_scale_to_length(camera_block + 0x240, camera_block + 0x240, 1.0f);
    FastVecCross(camera_block + 0x250, camera_block + 0x240, camera_block + 0x230);
    vec_scale_to_length(camera_block + 0x250, camera_block + 0x250, 1.0f);
}
