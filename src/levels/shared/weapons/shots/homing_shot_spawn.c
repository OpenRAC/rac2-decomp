#include "common.h"
#include "pvars/homing_shot.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern char g_camera_l00_position[];
extern void func_002A0F48(void *);
extern void FastVecScale(char *, char *, float);
extern float math_random_angle(void);
extern unsigned char g_kilonoid_weapon_index;
extern WeaponRow g_weapon_l00_table[];
extern char g_hero_l00_position[];
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, int);
extern char *moby_get_private_value_0(void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_add_transformed_or_copy(void *, void *, void *);
extern void moby_pulse_axis_scale(void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern float math_random_float_range(float, float);

/* Allocate a projectile and initialize its position, velocity and random phases. */
/* Creates a homing shot and sets its start place, speed and target. */
char *homing_l00_shot_spawn(char *position, Moby *source, Moby *target)
{
    Vec4 scratch_a,scratch_b,scratch_c,scratch_d;
    Moby *object = CreateMoby(0xCBB /* moby class 3259 */);
    HomingShotVars *state;
    char *info;
    float speed;
    if (object) {
        object->update_dist = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = source;
        object->state = 0;
        state = object->pvars;
        speed = (&g_weapon_l00_table[g_kilonoid_weapon_index])->shot_speed * 0.016666667f;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
            qcopy(object->position,g_camera_l00_position);
            FastVecScale((char *)&scratch_a,g_camera_l00_position+0x250,-0.5f);
            FastVecAdd(object->position,object->position,&scratch_a);
            FastVecScale((char *)&scratch_b,g_camera_l00_position+0x240,-0.25f);
            FastVecAdd(object->position,object->position,&scratch_b);
            FastVecScale((char *)&scratch_c,g_camera_l00_position+0x230,0.1f);
            FastVecAdd(object->position,object->position,&scratch_c);
            FastVecScale((char *)&scratch_d,g_camera_l00_position+0x230,20.0f);
            FastVecAdd(&scratch_d,g_camera_l00_position,&scratch_d);
            if(CollLine(g_camera_l00_position,&scratch_d,0,g_hero.moby,0)) qcopy(&scratch_d,g_hero_l00_position);
            FastVecSub(state->velocity,&scratch_d,object->position);
            vec_scale_to_length(state->velocity,state->velocity,speed);
        } else {
            if (g_hero.item_near_wall==1) {
                vec_scale_to_length(state->velocity,source->rot_rows[1],-speed);
                qcopy(object->position,position);
            } else {
                if(target) {
                    qcopy(&scratch_a,target->position);
                    info=moby_get_private_value_0(target);
                    if(info) {
                        gravity_get_up_direction(target->position,&scratch_b,1);
                        FastVecScale((char *)&scratch_b,(char *)&scratch_b,*(float *)(info+0x10));
                        FastVecAdd(&scratch_a,&scratch_a,&scratch_b);
                    }
                    FastVecSub(state->velocity,&scratch_a,position);
                    vec_scale_to_length(state->velocity,state->velocity,speed);
                } else vec_scale_to_length(state->velocity,source->rot_rows,speed);
                qcopy(object->position,position);
            }
        }
        state->velocity[3]=speed;
        vec_add_transformed_or_copy(state->velocity,state->velocity,position);
        moby_pulse_axis_scale(object);
        state->timer=FloatToInt(20.0f);
        { float duration = IntToFloat(state->timer);
            state->life_step=1.0f/duration; }
        object->scale=object->pclass->scale*6.0f;
        object->state=0;
        state->target=target;
        if(target) {
            info=moby_get_private_value_0(target);
            if(info) *(unsigned short *)(info+0x1E)|=0x80;
        }
        state->speed=0.0f;
        state->alpha=1.0f;
        speed=state->speed;
        state->roll_speed=math_random_float_range(speed,0.069813177f);
        state->pitch_speed=math_random_float_range(speed,0.13962635f);
        state->yaw_speed=math_random_float_range(speed,0.2792527f);
        object->rot[0]=math_random_angle();
        object->rot[1]=math_random_angle();
        object->rot[2]=math_random_angle();
        state->angle=math_random_angle();
        state->angle_2=math_random_angle();
        state->angle_3=math_random_angle();
        func_002A0F48(object);
    }
    return object;
}
