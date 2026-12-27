#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/chopper.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


extern int g_current_map_index MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern TargetInfo *moby_get_target_info(unsigned char *);
extern unsigned char *moby_get_or_find_target(void *, void *, float, float, float, float, float, int);
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
/* Looks for an enemy in front of the player and locks on to it, drawing a marker on the target. */
void weapon_update_target_lock(Moby *object)
{
    Vec4 point,projection,facing;
    ChopperVars *context=object->pvars;
    unsigned char *target;
    TargetInfo *descriptor;
    float aperture,distance;
    FastDecTimer(&context->release);
    if(object->state==1 && !g_hero.item_mode && !g_hero.item_near_wall && !context->release) {
        FastVecScale(&projection,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&projection,g_hero.motion.pos,&projection);
        vec_build_spherical_offset(facing.f,1.0f,g_hero.held_pose_rot[2],g_hero.held_pose_rot[1]);
        aperture=DEG(10);
        if(g_current_map_index==LEVEL_OOZLA && (void *)context->target_14 && (unsigned)(*(unsigned short *)((char *)(context->target_14) + 0xAA)-MOBY_CLASS_SWAMP_MONSTER_I_ARM)<2)
            aperture=0.30543268f;
        target=moby_get_or_find_target(&projection, &facing, aperture, DEG(20), 30.0f, DEG(45), DEG(35), 0);
        if(target) {
            if(target==(void *)context->target_18) {
                if(FastDecTimer(&context->acquire)) {context->target_14=target;context->release=2;}
            } else context->acquire=4;
        } else {context->target_14=0;context->acquire=4;}
        context->target_18=target;
    } else if(g_hero.item_mode) context->target_14=0;
    if(context->target_14) {
        descriptor=(unsigned char *)moby_get_target_info((void *)context->target_14);
        if(descriptor) {
            FastVecScale(&projection,context->target_14->rot_rows[2],descriptor->aim_height);
            FastVecAdd(&point,context->target_14->position,&projection);
        } else point.q=*(VecQuad *)context->target_14->position;
        distance=fast_vec_dist((Vec4 *)g_camera_l00.pos,&point);
        aperture=math_fabs(0.9f-distance*0.006666667f*0.65f);
        hud_add_moby_marker(object, aperture, 0xFF0FFF0F, &point, 0x26, 0.0f, -1, 90.0f, 4);
    }
}
