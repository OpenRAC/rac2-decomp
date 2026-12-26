#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
typedef int VelocityQuad __attribute__((mode(TI)));
extern float FastCos(float);
extern float FastSin(float);
extern float vec_length_xy(void *);
extern float cam_get_view_space_vector_length(void *);
extern float FastVecDot(void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void vec_set_length_xy(void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern void cam_set_view_space_height(void *,void *,float);
extern void cam_set_view_space_vector_length(void *,void *,float);
extern float hero_get_speed_along_forward(void *);

/* Approaches the requested velocity, increasing acceleration when reversing direction (PAL). */
void hero_approach_velocity_pal(float rate) {
    float target[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    float flat[4] __attribute__((aligned(16)));
    float angle,speed,dot,target_length,velocity_length;
    switch(g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        angle=g_hero.motion.move_yaw;speed=g_hero.target_speed;
        if(g_hero.state.control_mode==HERO_MODE_JUMP && g_hero.jump_blocked_ahead && g_hero.wall_hit) speed=0.10000001f;
        if(g_hero.on_no_walk_moby && g_hero.state.current==HERO_STATE_DOUBLE_JUMP && speed>0.020000001f) speed=0.020000001f;
        target[0]=FastCos(angle)*speed;
        target[1]=FastSin(angle)*speed;
        target[2]=g_hero.motion.velocity[2];
        dot=-(g_hero.motion.velocity[0]*target[0]+g_hero.motion.velocity[1]*target[1]);
        target_length=vec_length_xy(target);velocity_length=vec_length_xy(g_hero.motion.velocity);
        if(target_length==0.0f || velocity_length==0.0f) dot=0.0f;
        else {
            dot/=target_length;
            dot/=velocity_length;
        }
        dot+=1.0f;
        dot*=1.5f;
        if(dot>3.0f) dot=3.0f;
        if(dot<1.0f) dot=1.0f;
        rate*=dot;
        FastVecSub(target,target,g_hero.motion.velocity);
        if(vec_length_xy(target)>rate) vec_set_length_xy(target,target,rate);
        FastVecAdd(g_hero.motion.velocity,g_hero.motion.velocity,target);
        *(VelocityQuad *)temp=*(VelocityQuad *)g_hero.move_impulse;
        g_hero.ground_speed=g_hero.motion.forward_speed-hero_get_speed_along_forward(temp);
        if(g_hero.locked_on) g_hero.ground_speed=g_hero.motion.flat_speed;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        *(VelocityQuad *)temp=*(VelocityQuad *)g_hero.motion.move_dir;speed=g_hero.target_speed;
        cam_set_view_space_height(target,temp,0.0f);
        vec_scale_to_length(target,target,speed);
        cam_set_view_space_height(flat,g_hero.motion.velocity,0.0f);
        dot=-FastVecDot(flat,target);
        target_length=cam_get_view_space_vector_length(target);velocity_length=cam_get_view_space_vector_length(g_hero.motion.velocity);
        if(target_length==0.0f || velocity_length==0.0f) dot=0.0f;
        else {
            dot/=target_length;
            dot/=velocity_length;
        }
        dot+=1.0f;
        dot*=1.5f;
        if(dot>3.0f) dot=3.0f;
        if(dot<1.0f) dot=1.0f;
        rate*=dot;
        FastVecSub(target,target,g_hero.motion.velocity);
        cam_set_view_space_height(target,target,0.0f);
        if(cam_get_view_space_vector_length(target)>rate) cam_set_view_space_vector_length(target,target,rate);
        FastVecAdd(g_hero.motion.velocity,g_hero.motion.velocity,target);
        g_hero.ground_speed=g_hero.motion.forward_speed;
        if(g_hero.locked_on) g_hero.ground_speed=g_hero.motion.flat_speed;
        break;
    }
}
