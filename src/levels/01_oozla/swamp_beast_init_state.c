#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/oozla_swamp_beast.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/collision.h"


extern int g_level_frame_count_l01 MACRO_ADDR;
extern LevelPath *g_paths_l01[];
extern float g_swamp_beast_accel_param __attribute__((sda));
extern float g_swamp_beast_speed_param __attribute__((sda));
extern float g_swamp_beast_move_step_param __attribute__((sda));
extern float g_swamp_beast_angular_accel_param __attribute__((sda));
extern float g_swamp_beast_angular_speed_param __attribute__((sda));
extern float g_swamp_beast_angular_step_param __attribute__((sda));
extern float level_get_water_height(void);
extern void *hit_relay_create(u8 *,void *,u32,float,float);

/* Sets up a swimming creature when it appears: fixes its water height, speeds, turn rates and starting animation. */
void swamp_beast_init_state(Moby *object)
{
    OozlaSwampBeastVars *state = object->pvars;
    float height, scale, angularStep, movementStep;
    float acceleration, velocity, angularAcceleration, angularVelocity;
    int handle;
    if (g_level_frame_count_l01 == 0 && object->group != MOBY_NO_GROUP) *(s32 *)state->group_count = 0;
    height = level_get_water_height();
    if (height > 0.0f) state->height = height;
    if (!(height > 0.0f) && g_level_frame_count_l01 < 4) return;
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
    angularStep = g_swamp_beast_angular_step_param * DEG_PER_SEC(1);
    movementStep = g_swamp_beast_move_step_param * PER_SEC(1);
    state->info.aim_height = 0.5f;
    state->unk_210 = 1.0f;
    state->unk_21C = 5.0f;
    state->unk_220 = 6.0f;
    state->angular_step = angularStep;
    state->movement_step = movementStep;
    handle = math_random_int_range(120,0);
    scale = state->scale;
    acceleration = g_swamp_beast_accel_param*(scale*PER_SEC_SQ(1));
    velocity = g_swamp_beast_speed_param*(scale*PER_SEC(1));
    angularAcceleration = g_swamp_beast_angular_accel_param*(scale*DEG_PER_SEC_SQ(1));
    angularVelocity = g_swamp_beast_angular_speed_param*(scale*DEG_PER_SEC(1));
    state->move.radius = 1.0f;
    state->handle = handle;
    state->move.clearance = 0.2f;
    state->move.max_step_up = 0.25f;
    state->move.max_slope = DEG(30);
    state->move.max_step_down = 0.25f;
    state->move.walk_angle = DEG(30);
    state->move.gravity = 0.005f;
    moby_set_controller_speed_limits(object,acceleration,velocity,angularAcceleration,angularVelocity);
    if (state->chase_path != -1) path_compute_segment_lengths_l01(g_paths_l01[state->chase_path]);
    if (state->jump_path != -1) path_compute_segment_lengths_l01(g_paths_l01[state->jump_path]);
    if (state->start_path == -1) {
        if (state->is_airborne == 0) goto grounded;
    } else {
        path_compute_segment_lengths_l01(g_paths_l01[state->start_path]);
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
    moby_set_state(object,1,SWAMP_BEAST_IS_ON_LAND);
    if (object->next_seq != 0) anim_start_blended(object,0,0,2);
next:
    if (state->patrol_index != -1) {
        if (object->next_seq != 20) anim_start_blended(object,20,0,2);
        state->move.area_path = state->chase_path;
        state->aim_target = state->near_record;
        state->attack_distance = state->range;
        moby_set_state(object,6,SWAMP_BEAST_IS_ON_LAND);
    }
    qcopy(state->home, object->position);
    hit_relay_create(object,object->position,5,0.2f,2.0f);
    state->attack_distance = 0;
    state->aim_target = state->near_record;
}
