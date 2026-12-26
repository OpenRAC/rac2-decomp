#include "common.h"
#include "pvars/platinum_bolt.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern float FastCos(float), FastSin(float);
extern float FastAddRotations(float, float), fast_subtract_rotations(float, float);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(void *);
extern void FadeToBlack(int), hero_reset_for_area_start(int), hero_reset_position_and_direction(void *, void *, int, int);
extern int PlayMobySound(int, int, void *);
extern void SetCamera5Pose(void *, void *, int, int, int), object_copy_vector_to_selected(void *), cam_set_state_rotation(void *);
extern void anim_start_blended(void *, int, int, int), set_hero_animation(int, int, float);

extern unsigned char g_state_flag_c;
extern int g_camera_lock_flag;
/* Starts the hero arriving from a teleporter: places the hero in front of the moby, sets the camera and a sound, and moves the moby to its next state. */
void teleporter_start_arrival(Moby *moby) {
    float arrive_pos[4], arrive_rot[4], cam_pos[4], cam_rot[4];
    PlatinumBoltVars *vars = moby->pvars;
    arrive_pos[0] = FastCos(vars->base_position[3])*2.5f;
    arrive_pos[1] = FastSin(vars->base_position[3])*2.5f;
    arrive_pos[2] = 0;
    FastVecAdd(arrive_pos, arrive_pos, vars->base_position);
    vec_clear_128(arrive_rot);
    arrive_rot[2] = FastAddRotations(vars->base_position[3], 3.1415929794311523f);
    FadeToBlack(10);
    if (g_hero.vehicle_mode == 3) hero_reset_for_area_start(0);
    hero_reset_position_and_direction(arrive_pos, arrive_rot, 0x6F, 0);
    PlayMobySound(0, 0, moby);
    cam_pos[0] = FastCos(vars->base_position[3])*1.25f;
    cam_pos[1] = FastSin(vars->base_position[3])*1.25f;
    cam_pos[2] = 0;
    cam_pos[0] += FastCos(FastAddRotations(vars->base_position[3], 1.5707964897155762f))*4.0f;
    cam_pos[1] += FastSin(FastAddRotations(vars->base_position[3], 1.5707964897155762f))*4.0f;
    FastVecAdd(cam_pos, cam_pos, vars->base_position);
    cam_pos[2] += 1;
    vec_clear_128(cam_rot);
    cam_rot[2] = fast_subtract_rotations(vars->base_position[3], 1.5707964897155762f);
    SetCamera5Pose(cam_pos, cam_rot, 1, 0, 0);
    object_copy_vector_to_selected(cam_pos);
    cam_set_state_rotation(cam_rot);
    qcopy_nc(moby->position, g_hero.motion.pos);
    qcopy_nc(moby->rot, g_hero.motion.rot);
    if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 0);
    set_hero_animation(0x7B, 0, 0.0f);
    if (g_state_flag_c) moby->flags |= MOBY_MIRRORED;
    g_hero.hide_item = 1;
    g_camera_lock_flag = 1;
    moby->state = 2;
    vars->glint_delay = 60;
}
