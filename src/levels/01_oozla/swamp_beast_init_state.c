#include "common.h"
#include "structs/moby.h"
#include "pvars/oozla_swamp_beast.h"


extern int g_oozla_intro_stage MACRO_ADDR;
extern void *g_path_l01_table[];
extern float g_swamp_beast_accel_param __attribute__((sda));
extern float g_swamp_beast_speed_param __attribute__((sda));
extern float g_swamp_beast_move_step_param __attribute__((sda));
extern float g_swamp_beast_angular_accel_param __attribute__((sda));
extern float g_swamp_beast_angular_speed_param __attribute__((sda));
extern float g_swamp_beast_angular_step_param __attribute__((sda));
extern float level_get_water_height(void);
extern int FloatToInt(float);
extern int math_random_int_range(int,int);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(unsigned char *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern float coll_probe_ground_height_below(void *,int,float);
extern void *moby_spawn_linked_helper(u8 *,void *,u32,float,float);

/* Sets up a swimming creature when it appears: fixes its water height, speeds, turn rates and starting animation. */
void swamp_beast_init_state(Moby *object)
{
    OozlaSwampBeastVars *state = object->pvars;
    float height, scale, angularStep, movementStep;
    float acceleration, velocity, angularAcceleration, angularVelocity;
    int handle;
    if (g_oozla_intro_stage == 0 && object->group != MOBY_NO_GROUP) *(s32 *)state->group_count = 0;
    height = level_get_water_height();
    if (height > 0.0f) state->height = height;
    if (!(height > 0.0f) && g_oozla_intro_stage < 4) return;
    state->stage_seen = 0;
    if (object->group != MOBY_NO_GROUP) {
        *(s32 *)state->group_stage = 0;
        *(s32 *)state->next_stage = -1;
        *(s32 *)state->group_leader = -1;
    }
    qcopy(state->goal, object->position);
    state->info.look_range = FloatToInt(10.0f);
    state->info.look_height = FloatToInt(8.0f);
    state->reaction.behavior = 5;
    state->reaction.bounce = 0.4f;
    state->reaction.burn_particles = 1;
    state->reaction.state = 0;
    state->reaction.radius = 0.5f;
    state->reaction.height = 0.5f;
    if (state->scale == 0.0f) state->scale = 1.0f;
    state->info.weight = 3;
    state->info.radius = 6;
    angularStep = g_swamp_beast_angular_step_param * 0.00029088825f;
    movementStep = g_swamp_beast_move_step_param * 0.016666668f;
    state->info.aim_height = 0.5f;
    state->unk_210 = 1.0f;
    state->unk_21C = 5.0f;
    state->unk_220 = 6.0f;
    state->angular_step = angularStep;
    state->movement_step = movementStep;
    handle = math_random_int_range(120,0);
    scale = state->scale;
    acceleration = g_swamp_beast_accel_param*(scale*0.00027777778f);
    velocity = g_swamp_beast_speed_param*(scale*0.016666668f);
    angularAcceleration = g_swamp_beast_angular_accel_param*(scale*0.0000048481375f);
    angularVelocity = g_swamp_beast_angular_speed_param*(scale*0.00029088825f);
    state->move.radius = 1.0f;
    state->handle = handle;
    state->move.clearance = 0.2f;
    state->move.max_step_up = 0.25f;
    state->move.max_slope = 0.52359885f;
    state->move.max_step_down = 0.25f;
    state->move.walk_angle = 0.52359885f;
    state->move.gravity = 0.005f;
    moby_set_controller_speed_limits(object,acceleration,velocity,angularAcceleration,angularVelocity);
    if (state->chase_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->chase_path]);
    if (state->jump_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->jump_path]);
    if (state->start_path == -1) {
        if (state->is_airborne == 0) goto grounded;
    } else {
        path_l01_compute_segment_lengths(g_path_l01_table[state->start_path]);
        state->move.area_path = state->start_path;
        moby_set_state(object,1,1);
        object->position[2] = state->height;
    }
    if (state->is_airborne != 0) {
        moby_set_state(object,5,1);
        object->position[2] = state->height + -2.0f;
    }
    object->collision = 0;
    if (object->next_seq != 4) anim_start_blended(object,4,0,2);
    goto next;
grounded:
    object->position[2] = coll_probe_ground_height_below(object->position,0,0.5f);
    if (state->jump_path != -1)
        state->move.area_path = state->jump_path;
    else
        state->move.area_path = state->chase_path;
    object->command = 0;
    state->aim_target = state->far_record;
    state->attack_distance = state->range;
    moby_set_state(object,1,3);
    if (object->next_seq != 0) anim_start_blended(object,0,0,2);
next:
    if (state->patrol_index != -1) {
        if (object->next_seq != 20) anim_start_blended(object,20,0,2);
        state->move.area_path = state->chase_path;
        state->aim_target = state->near_record;
        state->attack_distance = state->range;
        moby_set_state(object,6,3);
    }
    qcopy(state->home, object->position);
    moby_spawn_linked_helper(object,object->position,5,0.2f,2.0f);
    state->attack_distance = 0;
    state->aim_target = state->near_record;
}
