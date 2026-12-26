#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WeaponUpdateTargetLockVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *target_14;
    /* 0x18 */ void *target_18;
    /* 0x1C */ s16 timer_1C;
    /* 0x1E */ s16 timer_1E;
} WeaponUpdateTargetLockVars;

typedef unsigned int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float v[4]; } Vector;
extern int g_current_map_index MACRO_ADDR;
extern Vector g_camera_l00_position;
extern int FastDecTimer(void *);
extern char *moby_get_private_value_0(unsigned char *);
extern void FastVecScale(void *,void *,float),FastVecAdd(void *,void *,void *);
extern void vec_build_spherical_offset(float *,float,float,float);
extern unsigned char *moby_get_or_find_target(void *,void *,int,float,float,float,float,float);
extern float fast_vec_dist(void *,void *),math_fabs(float);
extern void hud_add_moby_marker(void *,unsigned int,void *,int,int,int,float,float,float);

/* Looks for an enemy in front of the player and locks on to it, drawing a marker on the target.
 * (PAL) */
void weapon_update_target_lock_pal(Moby *object)
{
    Vector point,projection,facing;
    WeaponUpdateTargetLockVars *context=object->pvars;
    unsigned char *target,*descriptor;
    float aperture,distance;
    FastDecTimer(&context->timer_1E);
    if(object->state==1 && !g_hero.item_mode && !g_hero.item_near_wall && !context->timer_1E) {
        FastVecScale(&projection,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&projection,(Vector *)g_hero.motion.pos,&projection);
        vec_build_spherical_offset(facing.v,1.0f,g_hero.held_pose_rot[2],g_hero.held_pose_rot[1]);
        aperture=0.17453295f;
        if(g_current_map_index==1 && context->target_14 && (unsigned)(*(unsigned short *)((char *)(context->target_14) + 0xAA)-0xA8D)<2)
            aperture=0.30543268f;
        target=moby_get_or_find_target(&projection,&facing,0,aperture,0.3490659f,30.0f,0.78539824f,0.6108653f);
        if(target) {
            if(target==context->target_18) {
                if(FastDecTimer(&context->timer_1C)) {context->target_14=target;context->timer_1E=2;}
            } else context->timer_1C=3;
        } else {context->target_14=0;context->timer_1C=3;}
        context->target_18=target;
    } else if(g_hero.item_mode) context->target_14=0;
    if(context->target_14) {
        descriptor=(unsigned char *)moby_get_private_value_0(context->target_14);
        if(descriptor) {
            FastVecScale(&projection,((unsigned char *)context->target_14)+0xE0,*(float *)((char *)(descriptor) + 0x10));
            FastVecAdd(&point,((unsigned char *)context->target_14)+0x10,&projection);
        } else point.q=*(TI128 *)(((unsigned char *)context->target_14)+0x10);
        distance=fast_vec_dist(&g_camera_l00_position,&point);
        aperture=math_fabs(0.9f-distance*0.006666667f*0.65f);
        hud_add_moby_marker(object,0xFF0FFF0F,&point,0x26,-1,4,aperture,0.0f,90.0f);
    }
}
