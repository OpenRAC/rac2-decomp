#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);
/* part_spawn_debris_burst_pal, the PAL copy of part_spawn_debris_burst: the same C at 50 Hz, with the frame
 * constants rescaled and the particle lifetimes passed through the 5/6 scale. */
#include "pvars/falling_object2852.h"
#include "structs/moby.h"

extern s32 g_debris_sprite_a __attribute__((sda));
extern s32 g_debris_sprite_b __attribute__((sda));
extern f32 g_debris_color_a_base __attribute__((sda));
extern f32 g_debris_color_b_base __attribute__((sda));
extern f32 g_debris_color_c_base __attribute__((sda));
extern f32 g_debris_burst_speed __attribute__((sda));
extern f32 g_debris_rise_speed __attribute__((sda));
extern f32 g_debris_speed_a __attribute__((sda));
extern f32 g_debris_vel_w __attribute__((sda));
extern f32 g_debris_accel_w __attribute__((sda));
extern f32 g_debris_angle_spread __attribute__((sda));
extern s32 g_debris_count_a __attribute__((sda));
extern s32 g_debris_second_sprite_a __attribute__((sda));
extern s32 g_debris_second_sprite_b __attribute__((sda));
extern f32 g_debris_second_color_a_base __attribute__((sda));
extern f32 g_debris_second_color_b_base __attribute__((sda));
extern f32 g_debris_second_color_c_base __attribute__((sda));
extern f32 g_debris_second_speed_a __attribute__((sda));
extern f32 g_debris_second_speed_b __attribute__((sda));
extern f32 g_debris_second_vel_w __attribute__((sda));
extern f32 g_debris_second_accel_w __attribute__((sda));
extern f32 g_debris_second_angle_spread_a __attribute__((sda));
extern f32 g_debris_second_angle_spread_b __attribute__((sda));
extern s32 g_debris_count_b __attribute__((sda));
/* Spawns the debris particle burst for the object, thrown in the direction of its velocity (PAL: 50 Hz rates). */
void part_spawn_debris_burst_pal(Moby *moby) {
    f32 vel[4] __attribute__((aligned(16)));
    f32 accel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    FallingObject2852Vars *state = moby->pvars;
    f32 yaw, pitch, speed, angle;
    s32 i, life_a, life_b, life_c;
    Particle *particle;
    u8 *position;
    f32 *dest;
    vel[3]=g_debris_vel_w;
    accel[3]=g_debris_accel_w;
    yaw=fast_arc_tan(state->velocity_x,state->velocity_y);
    pitch=-fast_arc_tan(vec_length_xy(state),*(f32 *)&state->velocity_z);
    for(i=0;i<g_debris_count_a;i++) {
        dest=pos;
        position=moby->position;
        {
            qcopy(dest,position);
        }
        pos[0]+=math_random_float_range(-0.065f,0.065f);
        pos[1]+=math_random_float_range(-0.065f,0.065f);
        pos[2]+=math_random_float_range(-0.065f,0.065f);
        vec_build_spherical_offset(vel,g_debris_burst_speed*PAL_SPEED(PER_SEC(1)),yaw,pitch);
        vel[2]=math_random_float_range(g_debris_rise_speed*PAL_SPEED(PER_SEC(0.9f)),g_debris_rise_speed*PAL_SPEED(PER_SEC_SQ(66)));
        angle=math_random_float_range(-g_debris_angle_spread,g_debris_angle_spread)*DEG(1);
        speed=g_debris_speed_a;
        speed*=PAL_SPEED(PER_SEC(1));
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(accel,speed,angle,pitch);
        life_a=FloatToInt((math_random_float_range(g_debris_color_a_base,g_debris_color_a_base*2)*5.0f+2.0f)*0.16666667f);
        life_b=FloatToInt((math_random_float_range(g_debris_color_b_base,g_debris_color_b_base*1.2f)*5.0f+2.0f)*0.16666667f);
        life_c=FloatToInt((math_random_float_range(g_debris_color_c_base,g_debris_color_c_base*1.2f)*5.0f+2.0f)*0.16666667f);
        particle=part_spawn_trail(pos,vel,accel,g_debris_sprite_a,g_debris_sprite_b,life_a,life_b,life_c,-1);
        if(particle && (rand()&1)) particle->blend=0x48;
    }
    vel[3]=g_debris_second_vel_w;
    accel[3]=g_debris_second_accel_w;
    for(i=0;i<g_debris_count_b;i++) {
        qcopy(pos,moby->position);
        pos[0]+=math_random_float_range(-0.2f,0.2f);
        pos[1]+=math_random_float_range(-0.2f,0.2f);
        pos[2]+=math_random_float_range(-0.2f,0.2f);
        angle=math_random_float_range(-g_debris_second_angle_spread_b,g_debris_second_angle_spread_b)*DEG(1);
        speed=g_debris_second_speed_a;
        speed*=PAL_SPEED(PER_SEC(1));
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(vel,speed,angle,pitch);
        angle=math_random_float_range(-g_debris_second_angle_spread_a,g_debris_second_angle_spread_a)*DEG(1);
        speed=g_debris_second_speed_b;
        speed*=PAL_SPEED(PER_SEC(1));
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(accel,speed,angle,pitch);
        life_a=FloatToInt((math_random_float_range(g_debris_second_color_a_base,g_debris_second_color_a_base*2)*5.0f+2.0f)*0.16666667f);
        life_b=FloatToInt((math_random_float_range(g_debris_second_color_b_base,g_debris_second_color_b_base*1.2f)*5.0f+2.0f)*0.16666667f);
        life_c=FloatToInt((math_random_float_range(g_debris_second_color_c_base,g_debris_second_color_c_base*1.2f)*5.0f+2.0f)*0.16666667f);
        particle=part_spawn_trail(pos,vel,accel,g_debris_second_sprite_a,g_debris_second_sprite_b,life_a,life_b,life_c,-1);
        if(particle && (rand()&1)) particle->blend=0x48;
    }
}
