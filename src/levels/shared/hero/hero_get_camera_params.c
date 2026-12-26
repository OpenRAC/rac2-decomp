#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"


extern float g_look_rate_scale_a __attribute__((sda));

extern float g_look_sensitivity_a __attribute__((sda));

/* Gives the camera values for hero states 98 to 100 and 17. Returns 1 if it filled them in, otherwise 0. */
int hero_get_camera_params(float *height_out, float *pitch_out, float *yaw_out)
{
    Hero *hero_base = &g_hero;
    int hero_state = hero_base->state.current;

    if (hero_state >= 98 && hero_state <= 100) {
        if (height_out) *height_out = hero_base->target_pose[3];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * 4.8481374506081920117140e-06f;
        if (yaw_out) *yaw_out = g_look_sensitivity_a * 2.9088824521750211715698e-04f;
        return 1;
    }
    if (hero_state == 17) {
        if (height_out) *height_out = hero_base->motion.rot[2];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * 1.4544411897077225148678e-05f;
        if (yaw_out) *yaw_out = g_look_sensitivity_a * 8.7266473565250635147095e-04f;
        return 1;
    }
    return 0;
}

extern char g_camera_l00_position[];
/* Eases the camera height behind the hero and copies the hero camera data into the level camera block. */
void hero_update_camera_block(void) {
    Hero *hero = &g_hero;
    char *camera_block;
    float target_height;
    if (hero->view_height == 0.0f) hero->view_height = 1.5f;
    target_height = 1.5f;
    if (hero->state.current == HERO_STATE_CROUCH) target_height = 0.75f;
    math_step_value_toward_target(&hero->view_height, &hero->view_height_vel, target_height, 0.004444444552063942f, 0.004444444552063942f, 0.5333333611488342f);
    vec_scale_to_length(hero->view_pos, &hero->rot_matrix[8], hero->view_height);
    FastVecAdd(hero->view_pos, hero->view_pos, &hero->motion);
    if (hero->state.control_mode == HERO_MODE_QUICKSAND || hero->state.current == HERO_STATE_QUICKSAND_JUMP) {
        float min_height = hero->sink_surface_z + 0.75f;
        if (hero->view_pos[2] < min_height) hero->view_pos[2] = min_height;
    }
    camera_block = g_camera_l00_position;
    qcopy(camera_block, (g_hero.view_pos));
    qcopy(camera_block + 0x230, g_hero.view_dir);
    FastVecCross(camera_block + 0x240, camera_block + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
    vec_scale_to_length(camera_block + 0x240, camera_block + 0x240, 1.0f);
    FastVecCross(camera_block + 0x250, camera_block + 0x240, camera_block + 0x230);
    vec_scale_to_length(camera_block + 0x250, camera_block + 0x250, 1.0f);
}
