#include "common.h"
#include "structs/hero.h"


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

extern void func_0031DB00(void *, void *, float, float, float, float);
extern void func_L00_002EE3D0(void *, void *, float);
extern void func_L00_002EE108(void *, void *, void *);
extern void func_L00_002EE220(void *, void *, void *);
extern char g_camera_l00_position[];
/* Eases the camera height behind the hero and copies the hero camera data into the level camera block. */
void hero_update_camera_block(void) {
    Hero *hero = &g_hero;
    char *camera_block;
    float target_height;
    if (*(float *)((char *)(u8 *)hero + 0x151C) == 0.0f) *(float *)((char *)(u8 *)hero + 0x151C) = 1.5f;
    target_height = 1.5f;
    if (hero->state.current == HERO_STATE_CROUCH) target_height = 0.75f;
    func_0031DB00((char *)(u8 *)hero + 0x151C, (char *)(u8 *)hero + 0x1520, target_height, 0.004444444552063942f, 0.004444444552063942f, 0.5333333611488342f);
    func_L00_002EE3D0((char *)(u8 *)hero + 0x14D0, &hero->rot_matrix[8], *(float *)((char *)(u8 *)hero + 0x151C));
    func_L00_002EE108((char *)(u8 *)hero + 0x14D0, (char *)(u8 *)hero + 0x14D0, &hero->motion);
    if (hero->state.control_mode == HERO_MODE_QUICKSAND || hero->state.current == HERO_STATE_QUICKSAND_JUMP) {
        float min_height = hero->sink_surface_z + 0.75f;
        if (*(float *)((char *)(u8 *)hero + 0x14D8) < min_height) *(float *)((char *)(u8 *)hero + 0x14D8) = min_height;
    }
    camera_block = g_camera_l00_position;
    qcopy(camera_block, ((char *)&g_hero + 0x14D0));
    qcopy(camera_block + 0x230, ((char *)&g_hero + 0x14D0) + 0x10);
    func_L00_002EE220(camera_block + 0x240, camera_block + 0x230, ((char *)&g_hero + 0x14D0) - 0x14B0);
    func_L00_002EE3D0(camera_block + 0x240, camera_block + 0x240, 1.0f);
    func_L00_002EE220(camera_block + 0x250, camera_block + 0x240, camera_block + 0x230);
    func_L00_002EE3D0(camera_block + 0x250, camera_block + 0x250, 1.0f);
}
