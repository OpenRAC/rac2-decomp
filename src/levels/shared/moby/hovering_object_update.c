#include "names.h"
/* Hovering object: idle, launch and impact states.
   The hit counter is one macro-addressed word ($gp only in delay slots), the two
   spin ranges are (low, high) small-data pairs whose high halves take the macro
   form, and the player record is read through a pointer local. */
#include "common.h"

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
extern int g_hovering_object_count MACRO_ADDR;
/* Two (low, high) spin-rate ranges in small data. */
extern float g_hovering_object_spin_range_a[] __attribute__((sda));
extern float g_hovering_object_spin_range_b[] __attribute__((sda));
extern float g_hovering_object_tilt_x_amplitude __attribute__((sda));
extern float g_hovering_object_tilt_y_amplitude __attribute__((sda));
extern float g_hovering_object_sway_radius __attribute__((sda));
extern u8 g_hero_state[];
extern u8 g_zero_l02_vector[] MACRO_ADDR;
extern float math_random_angle(void);
extern float math_random_signed_float_range(float,float);
extern int math_random_int_below(int);
extern void anim_start_blended(void *,int,int,int);
extern void moby_set_state(void *,int,int);
extern float FastAddRotations(float,float);
extern float math_fast_sin_or_cos_b(float);
extern void euler_rotation_basis(void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_point_inside_record_volume(void *,int);
extern u8 *part_find_owned_effect_slot(void *,u32,int);
extern int math_random_int_range(int,int);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecSub(void *,void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern void transform_vector(void *,void *,void *);
extern float math_fast_float_e(float,float,float);
extern int CollLine(void *,void *,int,void *,int);
extern int flag_set_first_pending(void *);
extern int PlayMobySound(int,int,char *);
extern void part_l01_spawn_spark_burst(void *,void *,int,int,int,float,float,float);
extern int FastDecTimer(short *);
extern void vec_clear_128(void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris(char *,int,float *,u8,float,float,float,float);
extern void part_spawn_scaled_bolts(void *,int,float);
extern void moby_mark_spawned(void *);
extern void moby_pick_evasive_anim_state(void *);

/* Advance the hovering object's idle, launch and impact states. */
void hovering_object_update(u8 *object)
{
    Vector delta;
    /* The tilt input dies after 833F0. The later inverse has four rows. */
    union {
        struct { Vector angles; Vector rotation[3]; } tilt;
        Vector inverse[4];
    } workspace;
    Vector destination;
    u8 *effect=*(u8 **)(object+0x68);
    u8 *hit;
    int mode;
    switch(object[0x20]) {
    case 0:
        if(*(int *)(effect+0x40)) g_hovering_object_count=g_hovering_object_count-1;
        qcopy(effect,object+0x10);
        *(float *)(effect+0x10)=math_random_angle();
        *(float *)(effect+0x14)=math_random_angle();
        *(float *)(effect+0x18)=math_random_signed_float_range(g_hovering_object_spin_range_a[0],g_hovering_object_spin_range_a[1])*0.00029088825f;
        *(float *)(effect+0x1C)=math_random_signed_float_range(g_hovering_object_spin_range_b[0],g_hovering_object_spin_range_b[1])*0.00029088825f;
        *(int *)(effect+0x40)=0;
        *(float *)(effect+0x4C)=0.104719773f;
        object[0x40]=math_random_int_below((*(u8 **)(*(u8 **)(object+0x24)+0x48))[0x10]);
        *(short *)(effect+0x48)=180;
        mode=math_random_int_below(2)+1;
        if(object[0x43]!=mode) anim_start_blended(object,mode,0,5);
        moby_set_state(object,1,-1);
        break;
    case 1: {
        if(object[0x31]) {
            u8 *position=object+0x10;
            *(float *)(effect+0x10)=FastAddRotations(*(float *)(effect+0x10),*(float *)(effect+0x18));
            *(float *)(effect+0x14)=FastAddRotations(*(float *)(effect+0x14),*(float *)(effect+0x1C));
            *(float *)(object+0xF0)=g_hovering_object_tilt_x_amplitude*math_fast_sin_or_cos_b(*(float *)(effect+0x10));
            *(float *)(object+0xF4)=g_hovering_object_tilt_y_amplitude*math_fast_sin_or_cos_b(*(float *)(effect+0x14));
            workspace.tilt.angles.q=0;
            workspace.tilt.angles.f[0]=*(float *)(effect+0x10);
            workspace.tilt.angles.f[2]=*(float *)(effect+0x14);
            delta.q=workspace.tilt.angles.q;
            euler_rotation_basis(workspace.tilt.rotation,&delta);
            FastVecScale(position,&workspace.tilt.rotation[1],g_hovering_object_sway_radius);
            FastVecAdd(position,position,effect);
        }
        if(*(short *)(effect+0x3E)) {
            u8 *player=g_hero_state; if(*(u8 **)(player+0x33C)==object && *(int *)(player+0x340)) *(short *)(effect+0x3E)=2;
            if(*(short *)(effect+0x3E)==2) {
                *(float *)(effect+8)-=0.06666667f;
                if(*(int *)(effect+0x50) && coll_point_inside_record_volume(object+0x10,*(int *)(effect+0x50))) moby_set_state(object,3,-1);
            }
        }
        if(*(int *)(effect+0x40)) break;
        hit=part_find_owned_effect_slot(object,0x4210000,0);
        if(!hit) break;
        {
        g_hovering_object_count--;
        *(short *)(effect+0x4A)=math_random_int_range(30,60);
        qcopy(effect+0x20,hit+0x10);
        vec_scale_to_length(effect+0x20,effect+0x20,0.25f);
        FastVecSub(&delta,hit,object+0x10);
        matrix_from_basis_rows(workspace.inverse,object+0xC0);
        transform_vector(&delta,&delta,workspace.inverse);
        *(float *)(effect+0x30)=-(math_fast_float_e(delta.f[2],-1.0f,1.0f)*0.069813184f);
        *(float *)(effect+0x34)=math_fast_float_e(delta.f[1],-1.0f,1.0f)*0.052359886f;
        FastVecScale(&destination,effect+0x20,(float)*(short *)(effect+0x4A));
        FastVecAdd(&destination,object+0x10,&destination);
        if(CollLine(object+0x10,&destination,2,0,0)) *(short *)(effect+0x3C)=1;
        if(*(short *)(effect+0x3C)) moby_set_state(object,3,-1);
        else moby_set_state(object,2,-1);
        }
        break;
    }
    case 2:
        if(flag_set_first_pending(object)) PlayMobySound(0,0,object);
        delta.q=0; workspace.tilt.angles.q=0;
        delta.f[2]=0.06666667f;
        workspace.tilt.angles.f[2]=-0.5f;
        FastVecAdd(&workspace.tilt.angles,&workspace.tilt.angles,object+0x10);
        if(!math_random_int_below(2)) part_l01_spawn_spark_burst(&workspace.tilt.angles,&delta,1,0x40F0F0F0,1,0.0066666673f,0.9f,1.04f);
        *(float *)(object+0xF4)=FastAddRotations(*(float *)(object+0xF4),*(float *)(effect+0x30));
        *(float *)(object+0xF8)=FastAddRotations(*(float *)(object+0xF8),*(float *)(effect+0x34));
        FastVecAdd(object+0x10,object+0x10,effect+0x20);
        if(FastDecTimer((short *)(effect+0x4A))) moby_set_state(object,3,-1);
        break;
    case 3:
        if(*(short *)(effect+0x3C)) vec_clear_128(effect+0x20);
        SpawnExplosionEffects(object,g_zero_l02_vector,object+0x10,0.0f,0.0f,10,5,15,0.0f,0.0f,9.0f,*(float *)(object+0x2C)*10.0f,-1,0.0f,0,0,-1,0,0x810001);
        part_spawn_masked_debris((char *)object,0x3FFF,(float *)(effect+0x20),255,3.0f,6.0f,3.0f,6.0f);
        part_spawn_scaled_bolts(object,3,0.0f);
        PlayMobySound(1,0,object);
        moby_mark_spawned(object);
        return;
    }
    if(object[0x20]) moby_pick_evasive_anim_state(object);
}
