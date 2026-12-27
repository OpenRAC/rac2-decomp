#include "common.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/render.h"
/* ship_camera_init_pal, the PAL copy of ship_camera_init: the same C, where 0.016666668f becomes
   0.020000001f. */
#include "structs/moby.h"

extern int g_ship_state __attribute__((sda));

extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern float g_ship_pitch_stiffness __attribute__((sda));
extern float g_ship_pitch_damping __attribute__((sda));
extern float g_ship_pitch_max_step __attribute__((sda));
extern float g_ship_yaw_stiffness __attribute__((sda));
extern float g_ship_yaw_damping __attribute__((sda));
extern float g_ship_yaw_max_step __attribute__((sda));
extern float g_ship_pitch_limit __attribute__((sda));
extern float g_ship_yaw_limit __attribute__((sda));

extern float g_cam_init_pos_x __attribute__((sda));
extern float g_cam_init_pos_y __attribute__((sda));
extern float g_cam_init_pos_z __attribute__((sda));
extern float g_ship_speed __attribute__((sda));
extern int g_ship_horizontal_input_ramp __attribute__((sda));
extern int g_ship_vertical_input_ramp __attribute__((sda));
extern void cam_load_entry_vectors(void *a0);
extern void space_explosion_clear_slots(void);
extern void ship_save_settings(void);

/* Sets up the starting state of the level's camera object: default position, blocks and rates (PAL: 50 Hz rate). */
void ship_camera_init_pal(Camera *object)
{
    ShipCamState *state;
    ShipCamState *state2;
    ShipSteering *steering;
    ShipRoll *roll;
    ShipCameraInfo *info;
    HeroShipVars *vars;
    CameraDef *defs;
    Moby *mobys;
    float rate;

    state = object->state_buf;
    state->start_pos[0] = g_cam_init_pos_x;
    state->start_pos[1] = g_cam_init_pos_y;
    state->start_pos[2] = g_cam_init_pos_z;
    vec_clear_128(state->unk_10);
    state->climb = 0;
    state->climb_speed = 0;

    state2 = object->state_buf;
    steering = &state2->steering;
    steering->yaw_spring[0] = g_ship_yaw_stiffness;
    steering->yaw_spring[1] = g_ship_yaw_damping;
    steering->yaw_spring[2] = g_ship_yaw_max_step;
    steering->limits[1] = g_ship_pitch_limit;
    steering->limits[2] = g_ship_yaw_limit;
    steering->pitch_spring[0] = g_ship_pitch_stiffness;
    steering->pitch_spring[1] = g_ship_pitch_damping;
    steering->pitch_spring[2] = g_ship_pitch_max_step;
    steering->limits[0] = 0;
    steering->turn_frames = 0;
    steering->unk_18 = 0;
    steering->turn_angle = 0;
    steering->turn_mode = SHIP_TURN_NONE;
    steering->unk_1F = 0;
    vec_clear_128(state2->steering.speeds);
    vec_clear_128(state2->steering.angles);
    cam_load_entry_vectors(object);
    gfx_set_clamped_view_distance(4096.0f);

    defs = g_camera_defs_l05;
    mobys = g_moby_pool_start_l05;
    roll = &((ShipCamState *)object->state_buf)->roll;
    roll->frames = 0;
    roll->delay = 0;
    roll->warp_delay = 0;
    roll->direction = 0;
    rate = g_ship_speed * PAL_SPEED(PER_SEC(1));
    info = defs[object->def_index].info;
    info->hit_timer = 0;
    mobys += info->ship_moby;
    vars = mobys->pvars;
    vars->speed = rate;
    vars->rumble = -1;
    object->transition_state = CAMERA_TRANSITION_NONE;
    g_ship_state = SHIP_FLIES;
    space_explosion_clear_slots();
    g_ship_horizontal_input_ramp = 0;
    g_ship_vertical_input_ramp = 0;
    ship_save_settings();
}
