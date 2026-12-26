#include "common.h"
#include "pvars/bouncing_blast_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
/* Creates object 3790 with copied position/velocity and randomized rotation. */

extern int math_random_int_range(int,int);
extern float math_random_angle(void),math_random_float_range(float,float);
extern void euler_rotation_basis(void *,void *),math_build_axis_angle_quat(void *,void *,float),func_002A0F48(void *);
extern int part_alloc_effect_slot(void *,int,float,float,float);
extern int g_tumbling_debris_spin_min __attribute__((sda)),g_tumbling_debris_spin_max __attribute__((sda));
extern unsigned short g_tumbling_debris_duration __attribute__((sda));
extern float g_tumbling_debris_scale_default __attribute__((sda)),g_tumbling_debris_scale_alt __attribute__((sda));
/* Spawns a tumbling debris moby (class 3790) with the given position and velocity, a random
   orientation and a random spin. The third argument is added to the base lifetime, and a nonzero
   mode selects the other scale factor. Returns the moby, or 0 if none could be created. */
char *tumbling_debris_create(VecQuad *position,VecQuad *velocity,int extra_life,int mode)
{
    Moby *object;
    BouncingBlastProjectileVars *state;
    float spin_angle;
    int base_life;
    object=CreateMoby(3790 /* moby class 3790 */);
    if(object) {
        state=object->pvars;
        object->draw_dist=255; object->update_dist=255; object->state=0;
        *(VecQuad *)object->position=*position; *(VecQuad *)state->velocity=*velocity;
        state->trail_delay=math_random_int_range(g_tumbling_debris_spin_min,g_tumbling_debris_spin_max);
        object->flags|=MOBY_OWN_MATRIX;
        object->rot[0]=math_random_angle();
        object->rot[1]=math_random_angle();
        object->rot[2]=math_random_angle();
        euler_rotation_basis(object->rot_rows,object->rot);
        spin_angle=math_random_float_range(0.05235988646745682f,0.10471977293491364f);
        math_build_axis_angle_quat(state->quaternion,object->rot_rows[1],spin_angle);
        base_life=g_tumbling_debris_duration;
        state->range=mode;
        state->life=base_life+extra_life;
        if(mode!=0) object->scale*=g_tumbling_debris_scale_alt;
        else object->scale*=g_tumbling_debris_scale_default;
        state->effect_slot=part_alloc_effect_slot(object,0,1.0f,1.0f,1.0f);
        func_002A0F48(object);
    }
    return object;
}
