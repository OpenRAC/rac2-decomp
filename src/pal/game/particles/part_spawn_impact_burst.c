#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#define ANGLE_60 DEG(60) /* 60 degrees */
#define PER_FRAME PER_SEC(1) /* 1 / 60 */
#define RED 0x7F000080
#define WHITE 0x7F7F7F7F
extern Vec4 g_camera_eye __attribute__((nosda));
extern float ref_PAL_00307900_01 __attribute__((sda)); /* horizontalLow */
extern float ref_PAL_00307900_02 __attribute__((sda)); /* horizontalHigh */
extern float ref_PAL_00307900_03 __attribute__((sda)); /* verticalLow */
extern float ref_PAL_00307900_04 __attribute__((sda)); /* verticalHigh */
extern float ref_PAL_00307900_05 __attribute__((sda)); /* rotation */
extern float ref_PAL_00307900_06 __attribute__((sda)); /* sizeLow */
extern float ref_PAL_00307900_07 __attribute__((sda)); /* sizeHigh */
extern void *part_spawn_ground_effect(void *, int, float, float, u32, int, int, void *, float, int);

/* Scatter paired impact particles in the plane around the supplied point. */
void part_spawn_impact_burst_pal(void *origin, int count)
{
    Vec4 velocity, position, direction, axis, along_axis, pull;
    Particle *particle;
    float size, speed, angle, axis_length;
    int random, side, i;
    FastVecSub(&direction,&g_camera_eye,origin);
    moby_get_facing_direction(origin,&axis);
    axis_length=FastVecDot(&axis,&direction);
    FastVecScale(&along_axis,&axis,axis_length);
    FastVecSub(&direction,&direction,&along_axis);
    for (i = 0; i < count; i++) {
        size=math_random_float_range(ref_PAL_00307900_06,ref_PAL_00307900_07);
        side=math_random_int_below(2);
        if (side) ; else side--;
        angle=math_random_float_range(-1.0471977f,1.0471977f);
        math_apply_axis_rotation_to_quat(&velocity,&direction,&axis,angle);
        speed=math_random_float_range(ref_PAL_00307900_01,ref_PAL_00307900_02)*0.020000001f;
        vec_scale_to_length(&velocity,&velocity,speed);
        velocity.f[2]=math_random_float_range(ref_PAL_00307900_03,ref_PAL_00307900_04)*0.020000001f;
        position.q=*(VecQuad *)origin;
        position.f[0]+=math_random_signed_float_range(0.0f,0.15f);
        position.f[1]+=math_random_signed_float_range(0.0f,0.15f);
        position.f[2]+=math_random_signed_float_range(0.0f,0.15f);
        if (!(rand()&1)) {
            FastVecScale(&velocity,&velocity,1.5f);
            particle=part_spawn_ground_effect(&position,50,size*0.35f,size,0x7f000080,0,side,&velocity,ref_PAL_00307900_05*1.44f,1);
            if (particle) particle->draw_range=(char)FloatToInt(4.0f)+0x70;
            particle=part_spawn_ground_effect(&position,50,size*0.245f,size*0.7f,0x7f7f7f7f,1,-side,&velocity,ref_PAL_00307900_05*1.44f,1);
        } else {
            FastVecSub(&pull,&g_camera_eye,&position);
            vec_scale_to_length(&pull,&pull,speed);
            FastVecAdd(&velocity,&velocity,&pull);
            particle=part_spawn_ground_effect(&position,33,size*2.05f,size,0x7f000080,0,side,&velocity,ref_PAL_00307900_05*1.44f,1);
            if (particle) particle->draw_range=(char)FloatToInt(4.0f)+0x70;
            particle=part_spawn_ground_effect(&position,33,size*1.4350001f,size*0.7f,0x7f7f7f7f,1,-side,&velocity,ref_PAL_00307900_05*1.44f,1);
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}
