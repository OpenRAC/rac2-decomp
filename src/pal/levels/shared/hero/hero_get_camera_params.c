#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern float g_look_rate_scale_a __attribute__((sda));
extern float g_look_sensitivity_a __attribute__((sda));

/* Gives the camera values for hero states 98 to 100 and 17. Returns 1 if it filled them in, otherwise 0. */
int hero_get_camera_params_pal(float *height_out, float *pitch_out, float *yaw_out)
{
    Hero *p = &g_hero;
    int v = p->state.current;

    if (v >= 98 && v <= 100) {
        if (height_out) *height_out = p->target_pose[3];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * 6.981318e-06f;
        if (yaw_out) *yaw_out = g_look_sensitivity_a * 0.0003490659f;
        return 1;
    }
    if (v == 17) {
        if (height_out) *height_out = p->motion.rot[2];
        if (pitch_out) *pitch_out = g_look_rate_scale_a * 2.0943955e-05f;
        if (yaw_out) *yaw_out = g_look_sensitivity_a * 0.0010471977f;
        return 1;
    }
    return 0;
}

extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern char g_camera_l00_position[];

/* Eases the camera height behind the hero and copies the hero camera data into the level camera block. */
void hero_update_camera_block_pal(void) {
    Hero *player = &g_hero;
    char *camera;
    float target;
    if (*(float *)((char *)(u8 *)player + 0x151C) == 0.0f) *(float *)((char *)(u8 *)player + 0x151C) = 1.5f;
    target = 1.5f;
    if (player->state.current == HERO_STATE_CROUCH) target = 0.75f;
    math_step_value_toward_target((char *)(u8 *)player + 0x151C, (char *)(u8 *)player + 0x1520, target, 0.0064000003f, 0.0064000003f, 0.64000005f);
    vec_scale_to_length((char *)(u8 *)player + 0x14D0, &player->rot_matrix[8], *(float *)((char *)(u8 *)player + 0x151C));
    FastVecAdd((char *)(u8 *)player + 0x14D0, (char *)(u8 *)player + 0x14D0, player->motion.pos);
    if (player->state.control_mode == HERO_MODE_QUICKSAND || player->state.current == HERO_STATE_QUICKSAND_JUMP) {
        float height = player->sink_surface_z + 0.75f;
        if (*(float *)((char *)(u8 *)player + 0x14D8) < height) *(float *)((char *)(u8 *)player + 0x14D8) = height;
    }
    camera = g_camera_l00_position;
    qcopy(camera, ((char *)&g_hero + 0x14D0));
    qcopy(camera + 0x230, ((char *)&g_hero + 0x14D0) + 0x10);
    FastVecCross(camera + 0x240, camera + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
    vec_scale_to_length(camera + 0x240, camera + 0x240, 1.0f);
    FastVecCross(camera + 0x250, camera + 0x240, camera + 0x230);
    vec_scale_to_length(camera + 0x250, camera + 0x250, 1.0f);
}
