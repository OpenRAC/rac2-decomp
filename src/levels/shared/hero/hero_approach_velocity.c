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

/* Approach the requested velocity, increasing acceleration when reversing direction. */
void hero_approach_velocity(float rate) {
    float target_velocity[4] __attribute__((aligned(16)));
    float source_vec[4] __attribute__((aligned(16)));
    float current_dir[4] __attribute__((aligned(16)));
    float angle,speed,alignment,target_length,current_length;
    switch(g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        angle=g_hero.motion.move_yaw;speed=g_hero.target_speed;
        if(g_hero.state.control_mode==HERO_MODE_JUMP && g_hero.jump_blocked_ahead && g_hero.wall_hit) speed=0.0833333358f;
        if(g_hero.on_no_walk_moby && g_hero.state.current==HERO_STATE_DOUBLE_JUMP && speed>0.0166666675f) speed=0.0166666675f;
        target_velocity[0]=FastCos(angle)*speed;
        target_velocity[1]=FastSin(angle)*speed;
        target_velocity[2]=g_hero.motion.velocity[2];
        alignment=-(g_hero.motion.velocity[0]*target_velocity[0]+g_hero.motion.velocity[1]*target_velocity[1]);
        target_length=vec_length_xy(target_velocity);current_length=vec_length_xy(g_hero.motion.velocity);
        if(target_length==0.0f || current_length==0.0f) alignment=0.0f;
        else {
            alignment/=target_length;
            alignment/=current_length;
        }
        alignment+=1.0f;
        alignment*=1.5f;
        if(alignment>3.0f) alignment=3.0f;
        if(alignment<1.0f) alignment=1.0f;
        rate*=alignment;
        FastVecSub(target_velocity,target_velocity,g_hero.motion.velocity);
        if(vec_length_xy(target_velocity)>rate) vec_set_length_xy(target_velocity,target_velocity,rate);
        FastVecAdd(g_hero.motion.velocity,g_hero.motion.velocity,target_velocity);
        *(VelocityQuad *)source_vec=*(VelocityQuad *)g_hero.move_impulse;
        g_hero.ground_speed=g_hero.motion.forward_speed-hero_get_speed_along_forward(source_vec);
        if(g_hero.locked_on) g_hero.ground_speed=g_hero.motion.flat_speed;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        *(VelocityQuad *)source_vec=*(VelocityQuad *)g_hero.motion.move_dir;speed=g_hero.target_speed;
        cam_set_view_space_height(target_velocity,source_vec,0.0f);
        vec_scale_to_length(target_velocity,target_velocity,speed);
        cam_set_view_space_height(current_dir,g_hero.motion.velocity,0.0f);
        alignment=-FastVecDot(current_dir,target_velocity);
        target_length=cam_get_view_space_vector_length(target_velocity);current_length=cam_get_view_space_vector_length(g_hero.motion.velocity);
        if(target_length==0.0f || current_length==0.0f) alignment=0.0f;
        else {
            alignment/=target_length;
            alignment/=current_length;
        }
        alignment+=1.0f;
        alignment*=1.5f;
        if(alignment>3.0f) alignment=3.0f;
        if(alignment<1.0f) alignment=1.0f;
        rate*=alignment;
        FastVecSub(target_velocity,target_velocity,g_hero.motion.velocity);
        cam_set_view_space_height(target_velocity,target_velocity,0.0f);
        if(cam_get_view_space_vector_length(target_velocity)>rate) cam_set_view_space_vector_length(target_velocity,target_velocity,rate);
        FastVecAdd(g_hero.motion.velocity,g_hero.motion.velocity,target_velocity);
        g_hero.ground_speed=g_hero.motion.forward_speed;
        if(g_hero.locked_on) g_hero.ground_speed=g_hero.motion.flat_speed;
        break;
    }
}
