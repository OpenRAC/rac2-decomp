#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} OozlaPartSpawnVars;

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
extern f32 fast_arc_tan(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 math_random_float_range(f32, f32);
extern f32 FastAddRotations(f32, f32);
extern s32 FloatToInt(f32);
extern void vec_build_spherical_offset(void *, f32, f32, f32);
extern u8 *part_spawn_trail(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_001163B0(void);
/* Sprays two bursts of trail particles along the direction stored at the start of the moby's
   pvars: a tight, rising burst and then a wider, more scattered one. */
void part_spawn_debris_burst(Moby *moby) {
    f32 velocity[4] __attribute__((aligned(16)));
    f32 acceleration[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    OozlaPartSpawnVars *pvars = moby->pvars;
    f32 yaw, pitch, speed, angle;
    s32 i, color_a, color_b, color_c;
    u8 *particle;
    velocity[3]=g_debris_vel_w;
    acceleration[3]=g_debris_accel_w;
    yaw=fast_arc_tan(*(f32 *)pvars,pvars->unk_04);
    pitch=-fast_arc_tan(vec_length_xy(pvars),pvars->unk_08);
    for(i=0;i<g_debris_count_a;i++) {
        qcopy(position,moby->position);
        position[0]+=math_random_float_range(-0.065f,0.065f);
        position[1]+=math_random_float_range(-0.065f,0.065f);
        position[2]+=math_random_float_range(-0.065f,0.065f);
        vec_build_spherical_offset(velocity,g_debris_burst_speed*0.01666666753590107f,yaw,pitch);
        velocity[2]=math_random_float_range(g_debris_rise_speed*0.015000000596046448f,g_debris_rise_speed*0.018333334f);
        angle=math_random_float_range(-g_debris_angle_spread,g_debris_angle_spread)*0.01745329424738884f;
        speed=g_debris_speed_a;
        speed*=0.01666666753590107f;
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(acceleration,speed,angle,pitch);
        color_a=FloatToInt(math_random_float_range(g_debris_color_a_base,g_debris_color_a_base*2));
        color_b=FloatToInt(math_random_float_range(g_debris_color_b_base,g_debris_color_b_base*1.2f));
        color_c=FloatToInt(math_random_float_range(g_debris_color_c_base,g_debris_color_c_base*1.2f));
        particle=part_spawn_trail(position,velocity,acceleration,g_debris_sprite_a,g_debris_sprite_b,color_a,color_b,color_c,-1);
        if(particle && (func_001163B0()&1)) particle[3]=0x48;
    }
    velocity[3]=g_debris_second_vel_w;
    acceleration[3]=g_debris_second_accel_w;
    for(i=0;i<g_debris_count_b;i++) {
        qcopy(position,moby->position);
        position[0]+=math_random_float_range(-0.2f,0.2f);
        position[1]+=math_random_float_range(-0.2f,0.2f);
        position[2]+=math_random_float_range(-0.2f,0.2f);
        angle=math_random_float_range(-g_debris_second_angle_spread_b,g_debris_second_angle_spread_b)*0.01745329424738884f;
        speed=g_debris_second_speed_a;
        speed*=0.01666666753590107f;
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(velocity,speed,angle,pitch);
        angle=math_random_float_range(-g_debris_second_angle_spread_a,g_debris_second_angle_spread_a)*0.01745329424738884f;
        speed=g_debris_second_speed_b;
        speed*=0.01666666753590107f;
        angle=FastAddRotations(yaw,angle);
        vec_build_spherical_offset(acceleration,speed,angle,pitch);
        color_a=FloatToInt(math_random_float_range(g_debris_second_color_a_base,g_debris_second_color_a_base*2));
        color_b=FloatToInt(math_random_float_range(g_debris_second_color_b_base,g_debris_second_color_b_base*1.2f));
        color_c=FloatToInt(math_random_float_range(g_debris_second_color_c_base,g_debris_second_color_c_base*1.2f));
        particle=part_spawn_trail(position,velocity,acceleration,g_debris_second_sprite_a,g_debris_second_sprite_b,color_a,color_b,color_c,-1);
        if(particle && (func_001163B0()&1)) particle[3]=0x48;
    }
}
