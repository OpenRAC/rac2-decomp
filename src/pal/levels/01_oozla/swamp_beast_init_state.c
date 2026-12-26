#include "include_asm.h"

#include "common.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
extern int g_oozla_intro_stage MACRO_ADDR;
extern void *g_path_l01_table[];
extern float g_swamp_beast_accel_param __attribute__((sda));
extern float g_swamp_beast_speed_param __attribute__((sda));
extern float g_swamp_beast_move_step_param __attribute__((sda));
extern float g_swamp_beast_angular_accel_param __attribute__((sda));
extern float g_swamp_beast_angular_speed_param __attribute__((sda));
extern float g_swamp_beast_angular_step_param __attribute__((sda));
extern float level_get_water_height_pal(void);
extern int FloatToInt(float);
extern int math_random_int_range(int,int);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern float path_l01_compute_segment_lengths(unsigned char *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float coll_probe_ground_height_below(void *,int,float);
extern void *moby_spawn_linked_helper(u8 *,void *,u32,float,float);

/* Sets up a swimming creature when it appears: fixes its water height, speeds, turn rates and starting animation (PAL version). */
void swamp_beast_init_state_pal(Moby *moby)
{
    OozlaSwampBeastVars *state = moby->pvars;
    float height, scale, angular_step, movement_step;
    float acceleration, velocity, angular_acceleration, angular_velocity;
    int wait_time;
    if (g_oozla_intro_stage == 0 && moby->group != MOBY_NO_GROUP) *(int *)state->group_count = 0;
    height = level_get_water_height_pal();
    if (height > 0.0f) state->height = height;
    if (!(height > 0.0f) && g_oozla_intro_stage < 4) return;
    state->stage_seen = 0;
    if (moby->group != MOBY_NO_GROUP) {
        *(int *)state->group_stage = 0;
        *(int *)state->next_stage = -1;
        *(int *)state->group_leader = -1;
    }
    qcopy((((u8 *)state->goal)), moby->position);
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
    angular_step = g_swamp_beast_angular_step_param * 0.0003490659f;
    movement_step = g_swamp_beast_move_step_param * 0.020000001f;
    state->info.aim_height = 0.5f;
    state->unk_210 = 1.0f;
    state->unk_21C = 5.0f;
    state->unk_220 = 6.0f;
    state->angular_step = angular_step;
    state->movement_step = movement_step;
    wait_time = math_random_int_range(100,0);
    scale = state->scale;
    acceleration = g_swamp_beast_accel_param*(scale*0.00040000002f);
    velocity = g_swamp_beast_speed_param*(scale*0.020000001f);
    angular_acceleration = g_swamp_beast_angular_accel_param*(scale*6.981318e-06f);
    angular_velocity = g_swamp_beast_angular_speed_param*(scale*0.0003490659f);
    state->move.radius = 1.0f;
    state->handle = wait_time;
    state->move.clearance = 0.2f;
    state->move.max_step_up = 0.25f;
    state->move.max_slope = 0.52359885f;
    state->move.max_step_down = 0.25f;
    state->move.walk_angle = 0.52359885f;
    state->move.gravity = 0.0072000003f;
    moby_set_controller_speed_limits(moby,acceleration,velocity,angular_acceleration,angular_velocity);
    if (state->chase_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->chase_path]);
    if (state->jump_path != -1) path_l01_compute_segment_lengths(g_path_l01_table[state->jump_path]);
    if (state->start_path == -1) {
        if (state->is_airborne == 0) goto grounded;
    } else {
        path_l01_compute_segment_lengths(g_path_l01_table[state->start_path]);
        state->move.area_path = state->start_path;
        moby_set_state(moby,1,1);
        moby->position[2] = state->height;
    }
    if (state->is_airborne != 0) {
        moby_set_state(moby,5,1);
        moby->position[2] = state->height + -2.0f;
    }
    moby->collision = 0;
    if (moby->next_seq != 4) anim_start_blended_pal(moby,4,0,2);
    goto next;
grounded:
    moby->position[2] = coll_probe_ground_height_below(moby->position,0,0.5f);
    if (state->jump_path != -1)
        state->move.area_path = state->jump_path;
    else
        state->move.area_path = state->chase_path;
    moby->command = 0;
    state->aim_target = state->far_record;
    state->attack_distance = state->range;
    moby_set_state(moby,1,3);
    if (moby->next_seq != 0) anim_start_blended_pal(moby,0,0,2);
next:
    if (state->patrol_index != -1) {
        if (moby->next_seq != 20) anim_start_blended_pal(moby,20,0,2);
        state->move.area_path = state->chase_path;
        state->aim_target = state->near_record;
        state->attack_distance = state->range;
        moby_set_state(moby,6,3);
    }
    qcopy((((u8 *)state->home)), moby->position);
    moby_spawn_linked_helper(moby,moby->position,5,0.2f,2.0f);
    *(int *)&state->attack_distance = 0;
    state->aim_target = state->near_record;
}
