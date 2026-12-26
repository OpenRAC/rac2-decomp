#include "common.h"
#include "pvars/bouncing_blast_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
/* func_PAL_L00_0040E0B0, the PAL copy of func_L00_00409558: the same C, with the spin range
   scaled by 6/5, the random delay and the duration scaled by 5/6 at 50 Hz, and the duration
   read as a word. Creates object 3790 with copied position/velocity and randomized rotation. */

extern int math_random_int_range(int,int);
extern float math_random_angle(void),math_random_float_range(float,float);
extern void euler_rotation_basis(void *,void *),math_build_axis_angle_quat(void *,void *,float),func_002A0F48(void *);
extern int part_alloc_effect_slot(void *,int,float,float,float);
extern int g_tumbling_debris_spin_min __attribute__((sda)),g_tumbling_debris_spin_max __attribute__((sda));
extern int g_tumbling_debris_duration __attribute__((sda));
extern float g_tumbling_debris_scale_default __attribute__((sda)),g_tumbling_debris_scale_alt __attribute__((sda));
/* Creates a tumbling debris piece (moby class 3790) with the given position, velocity and lifetime, and a random spin. */
char *tumbling_debris_create_pal(VecQuad *position,VecQuad *velocity,int lifetime,int mode)
{
    Moby *object;
    BouncingBlastProjectileVars *state;
    float rotation;
    int duration;
    object=CreateMoby(3790);
    if(object) {
        state=object->pvars;
        object->draw_dist=255; object->update_dist=255; object->state=0;
        *(VecQuad *)object->position=*position; *(VecQuad *)state->velocity=*velocity;
        state->trail_delay=((s32)(math_random_int_range(g_tumbling_debris_spin_min,g_tumbling_debris_spin_max))*5+2)/6;
        object->flags|=MOBY_OWN_MATRIX;
        object->rot[0]=math_random_angle();
        object->rot[1]=math_random_angle();
        object->rot[2]=math_random_angle();
        euler_rotation_basis(object->rot_rows,object->rot);
        rotation=math_random_float_range(0.062831864f,0.12566373f);
        math_build_axis_angle_quat(state->quaternion,object->rot_rows[1],rotation);
        duration=((s32)(g_tumbling_debris_duration)*5+2)/6;
        state->range=mode;
        state->life=lifetime+duration;
        if(mode!=0) object->scale*=g_tumbling_debris_scale_alt;
        else object->scale*=g_tumbling_debris_scale_default;
        state->effect_slot=part_alloc_effect_slot(object,0,1.0f,1.0f,1.0f);
        func_002A0F48(object);
    }
    return object;
}
