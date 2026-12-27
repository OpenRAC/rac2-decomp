#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CheckpointState g_level_l19_checkpoint;
/* triggered_move_to_target_update_pal, the PAL copy of triggered_move_to_target_update: the same C, where 1.0f/12.0f becomes
 * 0.10000001f, the duration F(state,0x84) is scaled to 50 Hz, and three callees take their
 * func_PAL_ names. */
#include "pvars/triggered.h"

/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
extern int g_current_map_index;
extern u8 g_moby_group_flags[];
extern Cuboid *g_cuboids_l19 MACRO_ADDR;
extern Moby *g_moby_pool_start_l19;
extern CameraSystem g_camera_l19 NOT_SDA;
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,float,float,float,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,float,float,float,float,void *,int);
extern void hero_detach_from_object_pal(int);
/* Mover that glides to a waypoint when triggered, carrying the hero with it (PAL: 50 Hz timings). */
void triggered_move_to_target_update_pal(Moby *obj)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    TriggeredVars *state = obj->pvars;
    float ease;
    vec_copy(old_position, obj->position);
    vec_copy(old_rotation, obj->rot);
    switch ((*((u8 *)(obj)+0x20))) {
    case 0:
        if (state->target_index==-1) {
            obj->flags|=2;
            moby_set_state(obj,4,-1);
            return;
        }
        state->amount=0;
        state->ride.flags|=1;
        vec_copy(state->start_position, obj->position);
        vec_copy(state->start_rotation, obj->rot);
        if (g_level_l19_checkpoint.mobys.gone[state->linked_moby] ||
            ((*((u8 *)(obj)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(obj)+0xB0))+g_current_map_index*16]&128)) ||
            (state->cuboid!=-1 && coll_point_inside_region(g_hero.motion.pos,state->cuboid))) {
            qcopy_nc(obj->position,g_cuboids_l19[state->target_index].position);
            qcopy_nc(obj->rot,g_cuboids_l19[state->target_index].rotation);
            obj->flags|=2;
            if (!(*((u8 *)(state)+0x91))) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!(*((u8 *)(obj)+0xBC)) && !flag_is_third_pending_set(obj) && state->linked_moby!=-1 &&
            (*((u8 *)(&g_moby_pool_start_l19[state->linked_moby])+0x20))!=254 &&
            (*((u8 *)(&g_moby_pool_start_l19[state->linked_moby])+0x20))!=253 &&
            !((*((u8 *)(obj)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(obj)+0xB0))+g_current_map_index*16]&128)) &&
            (state->cuboid==-1 || !coll_point_inside_region(g_hero.motion.pos,state->cuboid))) goto effects;
        if (state->linked_moby_2!=-1) (*((u8 *)(&g_moby_pool_start_l19[state->linked_moby_2])+0xBC))=1;
        if ((*((u8 *)(state)+0x93))) moby_mark_table_entry_flagged((*((u8 *)(obj)+0xB0)));
        moby_set_state(obj,2,-1);
    effects:
        if (!(*((u8 *)(state)+0x91)) && moby_get_hit(obj,0x40000,0)) {
            if (state->linked_moby_2!=-1) (*((u8 *)(&g_moby_pool_start_l19[state->linked_moby_2])+0xBC))=1;
            FastVecAdd(delta,obj->rot_rows[1],obj->rot_rows[2]);
            vec_scale_to_length(delta,delta,0.10000001f);
            FastVecAdd(offset,obj->position,obj->rot_rows[2]);
            SpawnExplosionEffects_pal(obj,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris_pal(obj,31,3,6,3,6,delta,255);
            obj->flags|=1;
            (*((u8 *)(obj)+0x31))=0;
            obj->collision=0;
            if (obj->oclass==0x10ED) PlayMobySound(0,0,obj);
            if ((*((u8 *)(state)+0x93))) moby_mark_table_entry_flagged((*((u8 *)(obj)+0xB0)));
            moby_set_state(obj,2,-1);
        }
        (*((u8 *)(obj)+0xA8))=255;
        break;
    case 2:
        if (flag_set_first_pending(obj) && (obj->oclass==0xEDB || obj->oclass==0x1146)) PlayMobySound(0,0,obj);
        state->amount+=1.0f/((state->move_frames*5.0f+2.0f)*0.16666667f);
        if (state->amount>1) state->amount=1;
        ease=1.0f-FastCos(state->amount*PI);
        ease*=0.5f;
        FastVecSub(delta,g_cuboids_l19[state->target_index].position,state->start_position);
        FastVecScale(delta,delta,ease);
        FastVecAdd(obj->position,state->start_position,delta);
        (((Word *)(&obj->rot[2]))->f)=math_move_angle_toward_target(state->start_rotation[2],g_cuboids_l19[state->target_index].rotation[2],ease);
        (((Word *)(&obj->rot[1]))->f)=math_move_angle_toward_target(state->start_rotation[1],g_cuboids_l19[state->target_index].rotation[1],ease);
        (((Word *)obj->rot)->f)=math_move_angle_toward_target(state->start_rotation[0],g_cuboids_l19[state->target_index].rotation[0],ease);
        if (state->amount>=1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (state->linked_moby_2!=-1 && (*((u8 *)(&g_moby_pool_start_l19[state->linked_moby_2])+0xBC))) break;
        if ((*((u8 *)(state)+0x90))) { g_camera_l19.in_water=0; hero_detach_from_object_pal(0); }
        obj->flags|=2;
        break;
    }
    if ((*((u8 *)(obj)+0x20))<3) {
        FastVecSub(delta,obj->position,old_position);
        moby_ride_from_poses(&state->ride,delta,old_rotation,obj->rot);
    }
}
