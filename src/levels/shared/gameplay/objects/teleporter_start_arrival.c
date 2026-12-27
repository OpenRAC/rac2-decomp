#include "common.h"
#include "units.h"
#include "pvars/platinum_bolt.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/math.h"
extern void hero_reset_for_area_start(int);

extern unsigned char g_cheat_mirrored_hero;
extern int g_cutscene_active_flag_l01;
/* Starts the hero arriving from a teleporter: places the hero in front of the moby, sets the camera and a sound, and moves the moby to its next state. */
void teleporter_start_arrival(Moby *moby) {
    float arrive_pos[4], arrive_rot[4], cam_pos[4], cam_rot[4];
    PlatinumBoltVars *vars = moby->pvars;
    arrive_pos[0] = FastCos(vars->base_position[3])*2.5f;
    arrive_pos[1] = FastSin(vars->base_position[3])*2.5f;
    arrive_pos[2] = 0;
    FastVecAdd(arrive_pos, arrive_pos, vars->base_position);
    vec_clear_128(arrive_rot);
    arrive_rot[2] = FastAddRotations(vars->base_position[3], DEG(180));
    FadeToBlack(10);
    if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) hero_reset_for_area_start(0);
    hero_reset_position_and_direction(arrive_pos, arrive_rot, 0x6F, 0);
    PlayMobySound(0, 0, moby);
    cam_pos[0] = FastCos(vars->base_position[3])*1.25f;
    cam_pos[1] = FastSin(vars->base_position[3])*1.25f;
    cam_pos[2] = 0;
    cam_pos[0] += FastCos(FastAddRotations(vars->base_position[3], DEG(90)))*4.0f;
    cam_pos[1] += FastSin(FastAddRotations(vars->base_position[3], DEG(90)))*4.0f;
    FastVecAdd(cam_pos, cam_pos, vars->base_position);
    cam_pos[2] += 1;
    vec_clear_128(cam_rot);
    cam_rot[2] = fast_subtract_rotations(vars->base_position[3], DEG(90));
    SetCamera5Pose(cam_pos, cam_rot, 1, 0, 0);
    object_copy_vector_to_selected(cam_pos);
    cam_set_state_rotation(cam_rot);
    qcopy_nc(moby->position, g_hero.motion.pos);
    qcopy_nc(moby->rot, g_hero.motion.rot);
    if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 0);
    set_hero_animation(0x7B, 0, 0.0f);
    if (g_cheat_mirrored_hero) moby->flags |= MOBY_MIRRORED;
    g_hero.hide_item = 1;
    g_cutscene_active_flag_l01 = 1;
    moby->state = PLATINUM_BOLT_IS_SHOWN;
    vars->glint_delay = 60;
}
