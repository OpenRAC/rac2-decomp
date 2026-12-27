#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/hovering_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/impact.h"

extern int g_hovering_object_count MACRO_ADDR;
extern float g_hovering_object_spin_range_a[] __attribute__((sda));
extern float g_hovering_object_spin_range_b[] __attribute__((sda));
extern float g_hovering_object_tilt_x_amplitude __attribute__((sda));
extern float g_hovering_object_tilt_y_amplitude __attribute__((sda));
extern float g_hovering_object_sway_radius __attribute__((sda));
extern Vec4 g_zero_vector_l02 MACRO_ADDR;
extern void anim_start_blended_pal(void *,int,int,int);
extern float clamp_float(float,float,float);
extern void part_spawn_spark_burst_l01_pal(void *,void *,int,int,int,float,float,float);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_masked_debris_pal(char *,int,float *,u8,float,float,float,float);
extern void part_spawn_scaled_bolts_pal(void *,int,float);
extern void moby_pick_evasive_anim_state_pal(void *);

/* Advance the hovering object's idle, launch and impact states. */
void hovering_object_update_pal(Moby *object)
{
    Vec4 delta;
    /* The tilt input dies after 833F0. The later inverse has four rows. */
    union {
        struct { Vec4 angles; Vec4 rotation[3]; } tilt;
        Vec4 inverse[4];
    } workspace;
    Vec4 destination;
    HoveringObjectVars *effect=object->pvars;
    Impact *hit;
    int mode;
    switch(object->state) {
    case 0:
        if(effect->is_counted) g_hovering_object_count=g_hovering_object_count-1;
        qcopy(effect,object->position);
        effect->angle=math_random_angle();
        effect->angle_2=math_random_angle();
        effect->spin_speed_a=math_random_signed_float_range(g_hovering_object_spin_range_a[0],g_hovering_object_spin_range_a[1])*PAL_SPEED(DEG_PER_SEC(1));
        effect->spin_speed_b=math_random_signed_float_range(g_hovering_object_spin_range_b[0],g_hovering_object_spin_range_b[1])*PAL_SPEED(DEG_PER_SEC(1));
        effect->is_counted=0;
        effect->turn_speed=PAL_SPEED(PER_SEC(DEG(360)));
        object->frame=math_random_int_below((*(u8 **)(((u8 *)object->pclass)+0x48))[0x10]);
        effect->turn_delay=180;
        mode=math_random_int_below(2)+1;
        if(object->next_seq!=mode) anim_start_blended_pal(object,mode,0,5);
        moby_set_state(object,1,-1);
        break;
    case 1: {
        if(object->in_view) {
            u8 *position=object->position;
            effect->angle=FastAddRotations(effect->angle,effect->spin_speed_a);
            effect->angle_2=FastAddRotations(effect->angle_2,effect->spin_speed_b);
            object->rot[0]=g_hovering_object_tilt_x_amplitude*FastSin(effect->angle);
            object->rot[1]=g_hovering_object_tilt_y_amplitude*FastSin(effect->angle_2);
            workspace.tilt.angles.q=0;
            workspace.tilt.angles.f[0]=effect->angle;
            workspace.tilt.angles.f[2]=effect->angle_2;
            delta.q=(VecQuad)workspace.tilt.angles.q;
            euler_rotation_basis(workspace.tilt.rotation,&delta);
            FastVecScale(position,&workspace.tilt.rotation[1],g_hovering_object_sway_radius);
            FastVecAdd(position,position,effect);
        }
        if(effect->hero_on_top) {
            if(g_hero.ground_moby==object && g_hero.grounded_frames) effect->hero_on_top=2;
            if(effect->hero_on_top==2) {
                effect->fall_speed-=PAL_SPEED(PER_SEC(4));
                if(effect->area && coll_point_inside_record_volume(object->position,effect->area)) moby_set_state(object,3,-1);
            }
        }
        if(effect->is_counted) break;
        hit=moby_get_hit(object,0x4210000,0);
        if(!hit) break;
        g_hovering_object_count--;
        effect->timer=PAL_FRAMES(math_random_int_range(30,60));
        qcopy(effect->origin,hit->push);
        vec_scale_to_length(effect->origin,effect->origin,PAL_SPEED(0.25f));
        FastVecSub(&delta,hit,object->position);
        matrix_from_basis_rows(workspace.inverse,object->rot_rows);
        transform_vector(&delta,&delta,workspace.inverse);
        effect->tilt_speed_x=-(clamp_float(delta.f[2],-1.0f,1.0f)*0.08377582f);
        effect->tilt_speed_y=clamp_float(delta.f[1],-1.0f,1.0f)*PAL_SPEED(PER_SEC(DEG(180)));
        FastVecScale(&destination,effect->origin,(float)effect->timer);
        FastVecAdd(&destination,object->position,&destination);
        if(CollLine(object->position,&destination,2,0,0)) effect->is_blocked=1;
        if(effect->is_blocked) moby_set_state(object,3,-1);
        else moby_set_state(object,2,-1);
        break;
    }
    case 2:
        if(flag_set_first_pending(object)) PlayMobySound(0,0,object);
        delta.q=0; workspace.tilt.angles.q=0;
        delta.f[2]=PAL_SPEED(PER_SEC(4));
        workspace.tilt.angles.f[2]=-0.5f;
        FastVecAdd(&workspace.tilt.angles,&workspace.tilt.angles,object->position);
        if(!math_random_int_below(2)) part_spawn_spark_burst_l01_pal(&workspace.tilt.angles,&delta,1,0x40F0F0F0,1,0.008f,0.9f,1.04f);
        object->rot[1]=FastAddRotations(object->rot[1],effect->tilt_speed_x);
        object->rot[2]=FastAddRotations(object->rot[2],effect->tilt_speed_y);
        FastVecAdd(object->position,object->position,effect->origin);
        if(FastDecTimer((short *)&effect->timer)) moby_set_state(object,3,-1);
        break;
    case 3:
        if(effect->is_blocked) vec_clear_128(effect->origin);
        SpawnExplosionEffects_pal(object,&g_zero_vector_l02,object->position,0.0f,0.0f,10,5,15,0.0f,0.0f,9.0f,object->scale*10.0f,-1,0.0f,0,0,-1,0,0x810001);
        part_spawn_masked_debris_pal((char *)object,0x3FFF,effect->origin,255,3.0f,6.0f,3.0f,6.0f);
        part_spawn_scaled_bolts_pal(object,3,0.0f);
        PlayMobySound(1,0,object);
        DeleteMoby(object);
        return;
    }
    if(object->state) moby_pick_evasive_anim_state_pal(object);
}
