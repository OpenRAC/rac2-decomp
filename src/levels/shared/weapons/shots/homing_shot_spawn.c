#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } Vector;
extern char g_camera_l00_position[];
extern void func_002A0F48(void *);
typedef struct { char pad[0x2290]; char *camera; int mode; char gap[0x254]; short alternate; } ProjectileOwner;
extern ProjectileOwner g_hero_state;
extern void FastVecScale(char *, char *, float);
extern float math_random_angle(void);
extern unsigned char g_kilonoid_weapon_index;
typedef struct { char pad[0x50]; float speed; char rest[0x8C]; } ProjectileTuning;
extern ProjectileTuning g_weapon_l00_table[];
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
char *homing_l00_shot_spawn(char *position, char *source, char *target)
{
    Vector scratch_a,scratch_b,scratch_c,scratch_d;
    Moby *object = CreateMoby(0xCBB /* moby class 3259 */);
    char *state, *info;
    float speed;
    if (object) {
        object->update_dist = 255;
        object->flags = 256;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = source;
        object->state = 0;
        state = object->pvars;
        speed = (*(ProjectileTuning *)(g_kilonoid_weapon_index * 224 + (char *)g_weapon_l00_table)).speed * 0.016666667f;
        if (g_hero_state.mode==29 && (*(unsigned short *)(g_hero_state.camera+0x34)&1)) {
            qcopy(object->position,g_camera_l00_position);
            FastVecScale((char *)&scratch_a,g_camera_l00_position+0x250,-0.5f);
            FastVecAdd(object->position,object->position,&scratch_a);
            FastVecScale((char *)&scratch_b,g_camera_l00_position+0x240,-0.25f);
            FastVecAdd(object->position,object->position,&scratch_b);
            FastVecScale((char *)&scratch_c,g_camera_l00_position+0x230,0.1f);
            FastVecAdd(object->position,object->position,&scratch_c);
            FastVecScale((char *)&scratch_d,g_camera_l00_position+0x230,20.0f);
            FastVecAdd(&scratch_d,g_camera_l00_position,&scratch_d);
            if(CollLine(g_camera_l00_position,&scratch_d,0,g_hero_state.camera,0)) qcopy(&scratch_d,g_hero_l00_position);
            FastVecSub(state+0x20,&scratch_d,object->position);
            vec_scale_to_length(state+0x20,state+0x20,speed);
        } else {
            if (g_hero_state.alternate==1) {
                vec_scale_to_length(state+0x20,source+0xD0,-speed);
                qcopy(object->position,position);
            } else {
                if(target) {
                    qcopy(&scratch_a,target+0x10);
                    info=moby_get_private_value_0(target);
                    if(info) {
                        gravity_get_up_direction(target+0x10,&scratch_b,1);
                        FastVecScale((char *)&scratch_b,(char *)&scratch_b,*(float *)(info+0x10));
                        FastVecAdd(&scratch_a,&scratch_a,&scratch_b);
                    }
                    FastVecSub(state+0x20,&scratch_a,position);
                    vec_scale_to_length(state+0x20,state+0x20,speed);
                } else vec_scale_to_length(state+0x20,source+0xC0,speed);
                qcopy(object->position,position);
            }
        }
        *(float *)(state+0x2C)=speed;
        vec_add_transformed_or_copy(state+0x20,state+0x20,position);
        moby_pulse_axis_scale(object);
        *(int *)(state+0x38)=FloatToInt(20.0f);
        { float duration = IntToFloat(*(int *)(state+0x38));
            *(float *)(state+0x3C)=1.0f/duration; }
        object->scale=*(float *)(object->pclass+0x24)*6.0f;
        object->state=0;
        *(char **)(state+0x1C)=target;
        if(target) {
            info=moby_get_private_value_0(target);
            if(info) *(unsigned short *)(info+0x1E)|=0x80;
        }
        *(float *)(state+0x30)=0.0f;
        *(float *)(state+0x40)=1.0f;
        speed=*(float *)(state+0x30);
        *(float *)(state+0x44)=math_random_float_range(speed,0.069813177f);
        *(float *)(state+0x48)=math_random_float_range(speed,0.13962635f);
        *(float *)(state+0x4C)=math_random_float_range(speed,0.2792527f);
        object->rot[0]=math_random_angle();
        object->rot[1]=math_random_angle();
        object->rot[2]=math_random_angle();
        *(float *)(state+4)=math_random_angle();
        *(float *)(state+8)=math_random_angle();
        *(float *)(state+12)=math_random_angle();
        func_002A0F48(object);
    }
    return object;
}
