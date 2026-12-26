#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/collision.h"
#include "pvars/crawler.h"
#include "structs/moby.h"

#include "structs/hero.h"
extern u8 g_hero_position_vec[];

extern f32 g_ground_height_result;
extern int moby_turn_toward_target_and_step_pal(u8 *, void *, float);
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_request_l08_queue[];
extern u8 *g_collision_box_table[] __attribute__((sda));

/* Walks the Spitting Dune Crawler toward its goal at the given speed and turn rate, switches its wobble now and then, and sets its animation speed from how fast it moves (PAL: 50 Hz timings). */
int crawler_move_toward_goal_pal(u8 *object, float accel, float unused1, float damping,
                     float speed, float unused4, float turn, float friction) {
    u8 *state = *(u8 **)(object + 0x68);
    int result;
    float amount;

    moby_set_controller_speed_limits(object, speed * PAL_ACCEL(PER_SEC_SQ(1)),
                  turn * PAL_SPEED(PER_SEC(1)),
                  accel * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                  damping * PAL_SPEED(DEG_PER_SEC(1)));
    *(float *)(state + 0x154) = friction;
    if (fast_dec_word_timer(state + 0x474) != 0) {
        *(float *)(state + 0x46C) = -*(float *)(state + 0x46C);
        *(float *)(state + 0x470) = *(float *)(state + 0x46C) * 0.017453294f;
        *(int *)(state + 0x474) = ((s32)(math_random_float_range(30.0f, 90.0f)) * 5 + 2) / 6;
    }
    if (*(int *)(state + 0x48C) != 0 ||
        (object[0x20] == 8 && object[0x95] != 0) ||
        vec_distance_xy(object + 0x10, state + 0x3F0) < 5.0f)
        *(float *)(state + 0x470) = 0;
    result = moby_turn_toward_target_and_step_pal(object, state + 0x3F0, *(float *)(state + 0x470));
    amount = FastVecLength(state + 0x1C0);
    amount += math_fabs(*(float *)(state + 0x1D4));
    if (result & 15) {
        fast_dec_word_timer(state + 0x448);
        amount = math_fabs(*(float *)(state + 0x1D4)) + PAL_SPEED(PER_SEC(0.6f));
    }
    *(float *)(object + 0x48) = amount * 24.999998f;
    if (*(float *)(object + 0x48) > 1.5f)
        *(float *)(object + 0x48) = 1.5f;
    else if (*(float *)(object + 0x48) < 0.0f)
        *(float *)(object + 0x48) = 0;
    return result;
}

extern s32 g_cutscene_l08_active_flag[] __attribute__((sda));
extern s32 g_glider_flag_table[] __attribute__((sda));

/* the countdown runs while the entry is flagged, then the timer field saturates */
/* Counts down the crawler's timers and ages it by one frame (PAL: 50 Hz timings). */
void crawler_tick_timers_pal(Moby *moby)
{
    CrawlerVars *state = moby->pvars;
    u16 age;

    if (moby->command != 0) {
        moby->command = 0;
        if (state->chase_frames < 167) {
            state->chase_frames = PAL_FRAMES(math_random_int_range(300, 360));
            state->far_range = 12;
        }
    }
    age = moby->state_time;
    if (state->mood == 2) {
        if (fast_dec_word_timer(&state->chase_frames)) state->far_range = 3;
    }
    age = moby->state_time;
    if (age <= 0xFFFDu) moby->state_time = age + 1;
    if (moby->state == 8) {
        if (moby->behavior == 0) fast_dec_word_timer(&state->alert_frames);
    }
    fast_dec_word_timer(&state->delay);
    fast_dec_word_timer(&state->wander_frames);
}

extern int coll_test_hit_at_bone(void *, int, int, int, int, int, float, float, float);
extern int coll_cast_object_line(void *, void *, void *, int, int, int, int, float, float);

/* crawler_spawn_spit_effect_pal, the PAL copy of crawler_spawn_spit_effect: the same C, with speeds and
   accelerations times 6/5 and each particle lifetime scaled to 50 Hz, (x * 5 + 2) / 6. */
/* Makes the Spitting Dune Crawler's spit attack: a flash in front of it and two sprays of particles (PAL: 50 Hz timings). */
void crawler_spawn_spit_effect_pal(char *object)
{
    float origin[4], end[4], start[4], step[4], matrix[12], point[4];
    float velocity[4], accel[4], position[4];
    char *state = *(char **)(object + 0x68), *particle;
    float heading, angle;
    int trail_a, trail_b, trail_c;
    coll_test_hit_at_bone(object,1,1,0,1,0,0.5f,(float)*(u8 *)(state+0x34),1.0f);
    copy_matrix_rotation(matrix,object+0xC0);
    moby_transform_joint_to_world(object,1,point);
    qcopy_nc(origin,point);
    matrix[2]=0;
    qcopy_nc(start,origin);
    vec_scale_to_length(end,matrix,3.0f);
    if (*(int *)(state+0x250)) {
        if ((unsigned)(g_hero.state.control_mode-17)<2) end[2]=*(float *)(state+0x218)-start[2];
        else end[2]=*(float *)(state+0x248)-start[2];
        if (end[2]>1.2f) end[2]=1.2f;
        else if(end[2]<-1.2f) end[2]=-1.2f;
    }
    FastVecAdd(end,end,start);
    effect_create_timed(end,object,1,0x808080,127,30,255,0.5f);
    coll_cast_object_line(object,start,end,1,0,1,0,(float)*(u8 *)(state+0x34),1.0f);
    vec_scale_to_length(step,matrix+4,0.1f);
    FastVecAdd(start,start,step);
    FastVecAdd(end,end,step);
    end[2]+=math_random_float_range(-0.2f,0.2f);
    coll_cast_object_line(object,start,end,1,0,1,0,(float)*(u8 *)(state+0x34),1.0f);
    vec_scale_to_length(step,matrix+4,-0.2f);
    FastVecAdd(start,start,step);
    FastVecAdd(end,end,step);
    end[2]+=math_random_float_range(-0.2f,0.2f);
    coll_cast_object_line(object,start,end,1,0,1,0,(float)*(u8 *)(state+0x34),1.0f);
    heading=*(float *)(object+0xF8);
    velocity[3]=0.6f; accel[3]=1.5f;
    { int i; for(i=1;i>=0;i--) {
        qcopy_nc(position,origin);
        position[0]+=math_random_float_range(-0.065f,0.065f);
        position[1]+=math_random_float_range(-0.065f,0.065f);
        position[2]+=math_random_float_range(-0.065f,0.065f);
        velocity[0]=FastCos(heading)*PAL_SPEED(PER_SEC(17));
        velocity[1]=FastSin(heading)*PAL_SPEED(PER_SEC(17));
        velocity[2]=0;
        velocity[2]=math_random_float_range(0,0);
        angle=math_random_float_range(-90,90)*DEG(1);
        accel[0]=FastCos(FastAddRotations(heading,angle))*PAL_SPEED(PER_SEC_SQ(30));
        accel[1]=FastSin(FastAddRotations(heading,angle))*PAL_SPEED(PER_SEC_SQ(30));
        accel[2]=0;
        accel[2]=math_random_float_range(PAL_SPEED(PER_SEC(0.9f)),PAL_SPEED(PER_SEC_SQ(66)));
        trail_a=FloatToInt((math_random_float_range(2,4)*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        trail_b=FloatToInt((math_random_float_range(12,14.400001f)*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        trail_c=FloatToInt((math_random_float_range(200,PER_SEC(14400))*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        particle=part_spawn_trail(position,velocity,accel,0x40101080,0x10101080,trail_a,trail_b,trail_c,-1);
        if(particle && (rand()&1)) particle[3]=0x48;
    }
    }
    velocity[3]=0.05f; accel[3]=0.07f;
    { int i; for(i=1;i>=0;i--) {
        qcopy_nc(position,origin);
        position[0]+=math_random_float_range(-0.2f,0.2f);
        position[1]+=math_random_float_range(-0.2f,0.2f);
        position[2]+=math_random_float_range(-0.2f,0.2f);
        angle=math_random_float_range(-10,10)*DEG(1);
        velocity[0]=FastCos(FastAddRotations(heading,angle))*0.24000001f;
        velocity[1]=FastSin(FastAddRotations(heading,angle))*0.24000001f;
        velocity[2]=0;
        velocity[2]=math_random_float_range(0,0);
        angle=math_random_float_range(-90,90)*DEG(1);
        accel[0]=FastCos(FastAddRotations(heading,angle))*PAL_SPEED(PER_SEC_SQ(30));
        accel[1]=FastSin(FastAddRotations(heading,angle))*PAL_SPEED(PER_SEC_SQ(30));
        accel[2]=0;
        accel[2]=math_random_float_range(PAL_SPEED(PER_SEC_SQ(42)),0.030000001f);
        trail_a=FloatToInt((math_random_float_range(2,4)*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        trail_b=FloatToInt((math_random_float_range(20,24)*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        trail_c=FloatToInt((math_random_float_range(200,PER_SEC(14400))*5.0f+2.0f)*PAL_TO_USA_SPEED(PER_SEC(12)));
        particle=part_spawn_trail(position,velocity,accel,0x801010FF,0x801010FF,trail_a,trail_b,trail_c,-1);
        if(particle && (rand()&1)) particle[3]=0x48;
    }
    }
}
