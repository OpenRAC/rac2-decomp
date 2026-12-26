#include "names.h"
/* func_PAL_L16_003C7820, the PAL copy of func_L16_003C3A10: the same C, where scale func_002A7820(D_L16_001B0410,D_L16_001B0414). */
#include "common.h"
#include "pvars/bouncing_debris2.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void moby_init_child_from_parent(void *,void *);
extern float math_random_float_range(float,float);
extern void vec_random_direction(float *,float,float);
extern int math_random_int_range(int,int);
extern float g_debris_l16_scale_min __attribute__((sda));
extern float g_debris_l16_scale_max __attribute__((nosda));
extern float g_debris_l16_angle_min __attribute__((sda));
extern float g_debris_l16_angle_max __attribute__((nosda));
extern float g_debris_spin_min __attribute__((sda));
extern float g_debris_spin_max __attribute__((nosda));
extern int g_debris_l16_life_min __attribute__((sda));
extern int g_debris_l16_life_max __attribute__((nosda));
/* Spawns a bouncing debris piece from a parent moby with random scale, spin, angle and lifetime (PAL: 50 Hz lifetime). */
char *bouncing_debris_create_pal(char *parent,char *position,char *rotation)
{
    Moby *object=CreateMoby(0xa80);
    BouncingDebris2Vars *state;
    float factor;
    if (object != 0) {
        state=object->pvars;
        moby_init_child_from_parent(object,parent);
        factor=math_random_float_range(g_debris_l16_scale_min,g_debris_l16_scale_max);
        object->scale=object->pclass->scale*factor;
        *(VecQuad *)object->position=*(VecQuad *)position;
        *(VecQuad *)object->rot=*(VecQuad *)rotation;
        vec_random_direction((float *)state,0.060000002f,0.14000002f);
        vec_random_direction((float *)&state->pitch_speed,g_debris_l16_angle_min*0.0003490659f,g_debris_l16_angle_max*0.0003490659f);
        *(float *)((char *)state+0x20)=math_random_float_range(g_debris_spin_min,g_debris_spin_max)*0.00040000002f;
        state->timer_24=(((int)(math_random_int_range(g_debris_l16_life_min,g_debris_l16_life_max)) * 5 + 2) / 6);
    }
    return object;
}
