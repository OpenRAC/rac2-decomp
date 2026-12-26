#include "names.h"
/* Hovering object: idle, launch and impact states.
   The hit counter is one macro-addressed word ($gp only in delay slots), the two
   spin ranges are (low, high) small-data pairs whose high halves take the macro
   form, and the player record is read through a pointer local. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoveringObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 origin[4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 timer;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
} HoveringObjectVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
extern int g_hovering_object_count MACRO_ADDR;
/* Two (low, high) spin-rate ranges in small data. */
extern float g_hovering_object_spin_range_a[] __attribute__((sda));
extern float g_hovering_object_spin_range_b[] __attribute__((sda));
extern float g_hovering_object_tilt_x_amplitude __attribute__((sda));
extern float g_hovering_object_tilt_y_amplitude __attribute__((sda));
extern float g_hovering_object_sway_radius __attribute__((sda));
extern u8 g_zero_l02_vector[] MACRO_ADDR;
extern float math_random_angle(void);
extern float math_random_signed_float_range(float,float);
extern int math_random_int_below(int);
extern void anim_start_blended(void *,int,int,int);
extern void moby_set_state(void *,int,int);
extern float FastAddRotations(float,float);
extern float FastSin(float);
extern void euler_rotation_basis(void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_point_inside_record_volume(void *,int);
extern u8 *moby_get_hit(void *,u32,int);
extern int math_random_int_range(int,int);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecSub(void *,void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern void transform_vector(void *,void *,void *);
extern float clamp_float(float,float,float);
extern int CollLine(void *,void *,int,void *,int);
extern int flag_set_first_pending(void *);
extern int PlayMobySound(int,int,char *);
extern void part_l01_spawn_spark_burst(void *,void *,int,int,int,float,float,float);
extern int FastDecTimer(short *);
extern void vec_clear_128(void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris(char *,int,float *,u8,float,float,float,float);
extern void part_spawn_scaled_bolts(void *,int,float);
extern void DeleteMoby(void *);
extern void moby_pick_evasive_anim_state(void *);

/* Advance the hovering object's idle, launch and impact states. */
void hovering_object_update(Moby *object)
{
    Vector delta;
    /* The tilt input dies after 833F0. The later inverse has four rows. */
    union {
        struct { Vector angles; Vector rotation[3]; } tilt;
        Vector inverse[4];
    } workspace;
    Vector destination;
    HoveringObjectVars *effect=object->pvars;
    u8 *hit;
    int mode;
    switch(object->state) {
    case 0:
        if(effect->unk_40) g_hovering_object_count=g_hovering_object_count-1;
        qcopy(effect,object->position);
        effect->unk_10=math_random_angle();
        effect->unk_14=math_random_angle();
        effect->unk_18=math_random_signed_float_range(g_hovering_object_spin_range_a[0],g_hovering_object_spin_range_a[1])*0.00029088825f;
        effect->unk_1C=math_random_signed_float_range(g_hovering_object_spin_range_b[0],g_hovering_object_spin_range_b[1])*0.00029088825f;
        effect->unk_40=0;
        effect->unk_4C=0.104719773f;
        object->frame=math_random_int_below((*(u8 **)(((u8 *)object->pclass)+0x48))[0x10]);
        effect->unk_48=180;
        mode=math_random_int_below(2)+1;
        if(object->next_seq!=mode) anim_start_blended(object,mode,0,5);
        moby_set_state(object,1,-1);
        break;
    case 1: {
        if(object->in_view) {
            u8 *position=object->position;
            effect->unk_10=FastAddRotations(effect->unk_10,effect->unk_18);
            effect->unk_14=FastAddRotations(effect->unk_14,effect->unk_1C);
            object->rot[0]=g_hovering_object_tilt_x_amplitude*FastSin(effect->unk_10);
            object->rot[1]=g_hovering_object_tilt_y_amplitude*FastSin(effect->unk_14);
            workspace.tilt.angles.q=0;
            workspace.tilt.angles.f[0]=effect->unk_10;
            workspace.tilt.angles.f[2]=effect->unk_14;
            delta.q=workspace.tilt.angles.q;
            euler_rotation_basis(workspace.tilt.rotation,&delta);
            FastVecScale(position,&workspace.tilt.rotation[1],g_hovering_object_sway_radius);
            FastVecAdd(position,position,effect);
        }
        if(effect->unk_3E) {
            Hero *player = &g_hero; if(player->ground_moby==object && player->grounded_frames) effect->unk_3E=2;
            if(effect->unk_3E==2) {
                effect->unk_08-=0.06666667f;
                if(effect->unk_50 && coll_point_inside_record_volume(object->position,effect->unk_50)) moby_set_state(object,3,-1);
            }
        }
        if(effect->unk_40) break;
        hit=moby_get_hit(object,0x4210000,0);
        if(!hit) break;
        {
        g_hovering_object_count--;
        effect->timer=math_random_int_range(30,60);
        qcopy(effect->origin,hit+0x10);
        vec_scale_to_length(effect->origin,effect->origin,0.25f);
        FastVecSub(&delta,hit,object->position);
        matrix_from_basis_rows(workspace.inverse,object->rot_rows);
        transform_vector(&delta,&delta,workspace.inverse);
        effect->unk_30=-(clamp_float(delta.f[2],-1.0f,1.0f)*0.069813184f);
        effect->unk_34=clamp_float(delta.f[1],-1.0f,1.0f)*0.052359886f;
        FastVecScale(&destination,effect->origin,(float)effect->timer);
        FastVecAdd(&destination,object->position,&destination);
        if(CollLine(object->position,&destination,2,0,0)) effect->unk_3C=1;
        if(effect->unk_3C) moby_set_state(object,3,-1);
        else moby_set_state(object,2,-1);
        }
        break;
    }
    case 2:
        if(flag_set_first_pending(object)) PlayMobySound(0,0,object);
        delta.q=0; workspace.tilt.angles.q=0;
        delta.f[2]=0.06666667f;
        workspace.tilt.angles.f[2]=-0.5f;
        FastVecAdd(&workspace.tilt.angles,&workspace.tilt.angles,object->position);
        if(!math_random_int_below(2)) part_l01_spawn_spark_burst(&workspace.tilt.angles,&delta,1,0x40F0F0F0,1,0.0066666673f,0.9f,1.04f);
        object->rot[1]=FastAddRotations(object->rot[1],effect->unk_30);
        object->rot[2]=FastAddRotations(object->rot[2],effect->unk_34);
        FastVecAdd(object->position,object->position,effect->origin);
        if(FastDecTimer((short *)&effect->timer)) moby_set_state(object,3,-1);
        break;
    case 3:
        if(effect->unk_3C) vec_clear_128(effect->origin);
        SpawnExplosionEffects(object,g_zero_l02_vector,object->position,0.0f,0.0f,10,5,15,0.0f,0.0f,9.0f,object->scale*10.0f,-1,0.0f,0,0,-1,0,0x810001);
        part_spawn_masked_debris((char *)object,0x3FFF,effect->origin,255,3.0f,6.0f,3.0f,6.0f);
        part_spawn_scaled_bolts(object,3,0.0f);
        PlayMobySound(1,0,object);
        DeleteMoby(object);
        return;
    }
    if(object->state) moby_pick_evasive_anim_state(object);
}
