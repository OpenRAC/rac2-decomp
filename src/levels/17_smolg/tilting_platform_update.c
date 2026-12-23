#include "common.h"

/* func_L17_003C7C70 has a unit of its own: it needs -G8 for its $gp tuning values and -g,
   which gives the nop pairs retail has before each division, and its jump table is this
   unit's only .rodata. */

/* The tuning value the first rate divides by is read-only here: as const its load carries no
   anti-dependences on the flag stores, so sched1 issues it after the 360.0f numerator, which
   lengthens that constant's life and leaves $f20 to the scale constant, as in retail. */
extern const float g_tilt_platform_period __attribute__((sda));
extern float g_tilt_platform_amplitude __attribute__((sda));
extern float g_tilt_platform_sway_amp __attribute__((sda));
extern float g_tilt_platform_sway_period __attribute__((sda));
extern float g_tilt_platform_tilt_period __attribute__((sda));
extern float g_tilt_platform_hold_seconds __attribute__((sda));
extern float g_tilt_platform_tilt_seconds __attribute__((sda));
extern float g_tilt_platform_return_seconds __attribute__((sda));
extern float g_tilt_platform_scale_a __attribute__((sda));
extern float g_tilt_platform_drop_height __attribute__((sda));
extern void math_update_wrapped_angle_offset(void *,void *,void *,float,float,float),moby_scale_owner_words_by_angles(void *,void *,void *,float,float,float);
extern int hero_is_current_selected_id(void *),flag_set_first_pending(void *),math_fast_float_d(void *),FloatToInt(float);
extern void moby_set_state(void *,int,int);
extern int PlayMobySound(int,int,void *);
extern float IntToFloat(int),math_wrap_angle_to_pi(float),math_fast_sin_or_cos_b(float),math_fast_sin_or_cos_a(float),FastAddRotations(float,float),math_fast_float_g(float);
extern void FastVecSub(void *,void *,void *),mat_combine_and_store(void *,void *,void *,void *);
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } UpdateVector;
typedef struct {
    u8 pad00[0x3e];
    u16 flags3e;
    u8 pad40[0x4c];
    int flags8c;
    UpdateVector origin;
    float a0, a4, a8, ac;
    int b0, b4, b8;
} UpdateState;
typedef struct {
    u8 pad00[0x10];
    UpdateVector position;
    u8 mode;
    u8 pad21[0x13];
    u16 flags34;
    u8 pad36[0x32];
    UpdateState *state;
    u8 pad6c[0x84];
    UpdateVector rotation;
} UpdateObject;
/* Moves a tilting platform: it waits for a trigger, wobbles, tips over along an arc, then
   swings back up to where it started (moby class 2359). */
void tilting_platform_update(UpdateObject *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    float displacement[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float saved_rotation[4] __attribute__((aligned(16)));
    UpdateState *pvars;
    float wave_degrees_per_second;
    float degrees_to_radians_per_frame = 0.000290888245f;
    wave_degrees_per_second=360.0f/g_tilt_platform_period;
    *(Quad *)old_position=moby->position.q;
    *(Quad *)old_rotation=moby->rotation.q;
    pvars=moby->state;
    pvars->flags8c|=1;
    pvars->flags3e|=8;
    moby->flags34|=0x20;
    math_update_wrapped_angle_offset(moby,&pvars->a0,&pvars->a4,g_tilt_platform_amplitude,wave_degrees_per_second*degrees_to_radians_per_frame,-1.0f);
    moby_scale_owner_words_by_angles(moby,&pvars->a8,&pvars->ac,g_tilt_platform_sway_amp,(360.0f/g_tilt_platform_sway_period)*degrees_to_radians_per_frame,(360.0f/g_tilt_platform_tilt_period)*degrees_to_radians_per_frame);
    switch(moby->mode) {
    case 0:
        pvars->origin.q=*(Quad *)old_position;
        moby->mode=1;
        break;
    case 1:
        if(hero_is_current_selected_id(moby)) {
            moby_set_state(moby,2,-1);
            pvars->b0=FloatToInt(g_tilt_platform_hold_seconds*60.0f);
        }
        break;
    /* Shakes as a warning while the hold timer counts down, blending from the gentle sway into
       the shake. */
    case 2: {
        float progress;
        if(flag_set_first_pending(moby))PlayMobySound(0,0,moby);
        if(pvars->b0==60)PlayMobySound(0,0,moby);
        if(math_fast_float_d(&pvars->b0)) {
            pvars->b4=FloatToInt(g_tilt_platform_tilt_seconds*60.0f);
            moby->mode=3;
        } else {
            saved_rotation[0]=math_fast_sin_or_cos_b(math_wrap_angle_to_pi(IntToFloat(pvars->b0)*0.75f))*0.017453294f;
            saved_rotation[1]=math_fast_sin_or_cos_a(math_wrap_angle_to_pi(IntToFloat(pvars->b0)*0.89f))*0.017453294f;
            if((float)pvars->b4>g_tilt_platform_hold_seconds*60.0f-30.0f) {
                progress=IntToFloat(pvars->b0)/(g_tilt_platform_hold_seconds*60.0f-30.0f);
                moby->rotation.f[0]=moby->rotation.f[0]*progress+saved_rotation[0]*(1.0f-progress);
                moby->rotation.f[1]=moby->rotation.f[1]*progress+saved_rotation[1]*(1.0f-progress);
            } else {
                moby->rotation.f[1]=saved_rotation[1];
                moby->rotation.f[0]=saved_rotation[0];
            }
        }
        break;
    }
    case 3: {
        float progress,radius,b,offset_x,offset_y;
        progress=IntToFloat(pvars->b4)/(g_tilt_platform_tilt_seconds*60.0f);
        radius=(1.0f-progress)*g_tilt_platform_scale_a;
        moby->rotation.f[1]=0;
        moby->rotation.f[0]=(1.0f-progress)*1.57079649f;
        offset_x=math_fast_sin_or_cos_a(FastAddRotations(1.57079649f,moby->rotation.f[2]));
        b=math_fast_sin_or_cos_b(moby->rotation.f[0]);
        offset_x*=radius*b;
        moby->position.f[0]=offset_x;
        offset_y=math_fast_sin_or_cos_b(FastAddRotations(1.57079649f,moby->rotation.f[2]));
        b=math_fast_sin_or_cos_b(moby->rotation.f[0]);
        offset_y*=radius*b;
        moby->position.f[1]=offset_y;
        moby->position.f[2]=0;
        moby->position.f[0]+=pvars->origin.f[0];
        offset_y+=pvars->origin.f[1];
        moby->position.f[1]=offset_y;
        radius*=math_fast_sin_or_cos_a(moby->rotation.f[0]);
        moby->position.f[2]=pvars->origin.f[2]-radius;
        moby->position.f[2]-=math_fast_sin_or_cos_a(progress*1.57079649f)*g_tilt_platform_drop_height;
        pvars->flags8c&=~1;
        pvars->flags3e&=~8;
        moby->flags34&=~0x20;
        if(math_fast_float_d(&pvars->b4)) {
            moby->mode=4;
            pvars->b8=FloatToInt(g_tilt_platform_return_seconds*60.0f);
        }
        break;
    }
    case 4: {
        float progress,radius,b,c,offset_x,offset_y;
        progress=IntToFloat(pvars->b8)/(g_tilt_platform_return_seconds*60.0f);
        *(Quad *)saved_rotation=moby->rotation.q;
        c=1.0f-progress;
        radius=(1.0f-c)*g_tilt_platform_scale_a;
        moby->rotation.f[0]=math_fast_float_g((saved_rotation[0]*c+c*4.71238947f)+1.57079649f);
        moby->rotation.f[1]=saved_rotation[1]*c;
        offset_x=math_fast_sin_or_cos_a(FastAddRotations(1.57079649f,moby->rotation.f[2]));
        b=math_fast_sin_or_cos_b(moby->rotation.f[0]);
        offset_x*=radius*b;
        moby->position.f[0]=offset_x;
        offset_y=math_fast_sin_or_cos_b(FastAddRotations(1.57079649f,moby->rotation.f[2]));
        b=math_fast_sin_or_cos_b(moby->rotation.f[0]);
        offset_y*=radius*b;
        moby->position.f[1]=offset_y;
        moby->position.f[2]=0;
        moby->position.f[0]+=pvars->origin.f[0];
        offset_y+=pvars->origin.f[1];
        moby->position.f[1]=offset_y;
        radius*=math_fast_sin_or_cos_a(moby->rotation.f[0]);
        moby->position.f[2]=pvars->origin.f[2]-radius;
        moby->position.f[2]-=math_fast_sin_or_cos_a(c*1.57079649f)*g_tilt_platform_drop_height;
        pvars->flags8c&=~1;
        pvars->flags3e&=~8;
        moby->flags34&=~0x20;
        if(math_fast_float_d(&pvars->b8)) {
            moby->mode=1;
            {
                Quad home = pvars->origin.q;
                moby->rotation.q=*(Quad *)saved_rotation;
                moby->position.q=home;
            }
        }
        break;
    }
    }
    /* Only while it is still level does the platform carry its riders along. */
    if(moby->mode<3) {
        FastVecSub(displacement,&moby->position,old_position);
        mat_combine_and_store((u8 *)pvars+0x50,displacement,old_rotation,&moby->rotation);
    }
}
