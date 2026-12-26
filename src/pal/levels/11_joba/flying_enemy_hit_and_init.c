#include "include_asm.h"

#include "common.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
extern int g_hero_l11_input_blocked __attribute__((sda));
extern char g_camera_l11_position[];
extern int FloatToInt(float);
extern float math_random_float_range(float,float);
extern int math_random_int_below(int);
extern void enemy_reset_to_idle_pal(char *);
extern char *moby_get_hit(char *,int,int);
extern char *arena_get_center_point(int);
extern void FastVecSub(float *,const float *,const float *);
extern void vec_scale_to_length(char *,char *,float);
extern float FastVecDot(void *,void *);
extern float FastVecLength(void *);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern void enemy_update_target_lock(char *);
extern void matrix_from_basis_rows(void *,void *);
extern void gravity_get_up_direction(void *,void *,int);
extern int arena_is_point_in_inner_zone(int,void *);
extern void moby_set_state(void *,int,int);
extern float func_L00_002EE290(void *);
extern void FastVecAdd(char *,char *,char *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(char *);

/* Initializes the object, adjusts hit velocity, and keeps active movement near its target. */
void flying_enemy_hit_and_init_pal(Moby *moby) {
    char *vars=(moby->pvars), *hit;
    float vector[4], angle, ground_z;
    if ((moby->state)==0) {
        (((JobaEnemy3Vars *)vars)->info.look_range)=FloatToInt(15.0f);
        (((JobaEnemy3Vars *)vars)->info.look_height)=FloatToInt(4.0f);
        (((JobaEnemy3Vars *)vars)->info.unk_09)=1;
        ((char *)((JobaEnemy3Vars *)vars)->blocks.move)=((char *)&((JobaEnemy3Vars *)vars)->move.radius);
        angle=math_random_float_range(15.0f,40.0f)*0.017453294f;
        if(math_random_int_below(2)) angle=-angle;
        (((JobaEnemy3Vars *)vars)->angle)=angle;
        if(math_random_int_below(2)==1) (moby->flags)|=0x8000;
        (((JobaEnemy3Vars *)vars)->is_dying)=0;
        (((JobaEnemy3Vars *)vars)->reaction.state)=10;
        (((JobaEnemy3Vars *)vars)->reaction.behavior)=4;
        (((JobaEnemy3Vars *)vars)->reaction.height)=0.65f;
        (((JobaEnemy3Vars *)vars)->reaction.radius)=0.6f;
        (((JobaEnemy3Vars *)vars)->move.radius)=0.6f;
        (((JobaEnemy3Vars *)vars)->move.clearance)=0.05f;
        (((JobaEnemy3Vars *)vars)->reaction.bounce)=0.4f;
        (((JobaEnemy3Vars *)vars)->move.max_step_up)=0.4f;
        (((JobaEnemy3Vars *)vars)->move.max_step_down)=0.4f;
        (((JobaEnemy3Vars *)vars)->move.arrive_distance)=0.01f;
        (((JobaEnemy3Vars *)vars)->move.max_slope)=1.5707964897155762f;
        (((JobaEnemy3Vars *)vars)->move.walk_angle)=0.523598849773407f;
        (((JobaEnemy3Vars *)vars)->move.gravity)=0.004f;
        (((JobaEnemy3Vars *)vars)->info.weight)=3;
        enemy_reset_to_idle_pal(moby);
    }
    if((moby->behavior)>=2) {
        hit=moby_get_hit(moby,0x10000,1);
        if(hit) {
            char *other=(*(char * *)((char *)(hit)+0x20));
            if(other && !(moby->in_view) &&
            ((*(short *)((char *)(other)+0xAA))==0xA03 || (*(short *)((char *)(other)+0xAA))==0xB89)) (*(int *)((char *)(hit)+0x2C))=0;
            if((((JobaEnemy3Vars *)vars)->was_hit)) {
                char *velocity=hit+0x10;
                FastVecSub(vector,(float *)arena_get_center_point(((int)moby->parent)),(float *)moby->position);
                vector[2]=0;
                vec_scale_to_length((char *)vector,(char *)vector,1.0f);
                vec_scale_to_length((char *)vector,(char *)vector,FastVecDot(velocity,vector));
                angle=FastVecLength(velocity);
                FastVecSub((float *)velocity,(float *)velocity,vector);
                vec_scale_to_length(velocity,velocity,angle);
            }
        }
        if(moby_apply_damage_to_object_pal(moby,&((JobaEnemy3Vars *)vars)->reaction.fade.timer,0)==5) {
            (*(int *)((JobaEnemy3Vars *)vars)->reaction.spin)=0;
            (((JobaEnemy3Vars *)vars)->reaction.spin[1])=1.0053098f;
        }
        enemy_update_target_lock(moby);
        if((((JobaEnemy3Vars *)vars)->was_hit)) {
            matrix_from_basis_rows(((JobaEnemy3Vars *)vars)->rot_rows,moby->rot_rows);
            gravity_get_up_direction(moby->position,vars+0x240,0);
            if(!arena_is_point_in_inner_zone(((int)moby->parent),moby->position)) {
                (*(int *)&((JobaEnemy3Vars *)vars)->info.health)=0;
                moby_set_state(moby,11,4);
            }
            if((moby->state)!=11) {
                ground_z=(moby->position[2]);
                FastVecSub(vector,(float *)moby->position,(float *)arena_get_center_point(((int)moby->parent)));
                vector[2]=0;
                if(func_L00_002EE290(vector)>225.0f) {
                    vec_scale_to_length((char *)vector,(char *)vector,15.0f);
                    FastVecAdd(moby->position,(char *)vector,arena_get_center_point(((int)moby->parent)));
                    (moby->position[2])=ground_z;
                }
            }
        }
    }
    if(!(((JobaEnemy3Vars *)vars)->was_hit) && (moby->state)!=11 && !g_hero_l11_input_blocked) {
        (moby->flags)|=0x400;
        if((moby->in_view) && fast_vec_dist(moby->position,g_camera_l11_position)<24.0f) {
            moby_update_ground_check(moby);
            (moby->shadow_range)=22;
        }
    } else (moby->flags)&=0xFBFF;
    if((moby->state)>=2 && (((JobaEnemy3Vars *)vars)->info.morph)==2) enemy_reset_to_idle_pal(moby);
}
