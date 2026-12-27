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

extern CheckpointState g_level_l18_checkpoint;
/* triggered_l18_mover_update_pal, the PAL copy of triggered_l18_mover_update: the same C, where rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename hero_detach_from_object becomes hero_detach_from_object_pal; expr 0.083333336f becomes 0.10000001f; wrap F(state,0x84) (({e}) * 5.0f + 2.0f) * 0.16666667f; wrap ((F(state,0x84)) * 5.0f + 2.0f) * 0.16666667f (({e}) * . */
#include "pvars/damosel_triggered_mover.h"

/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
extern int g_current_map_index;
extern u8 g_moby_group_flags[];

extern Cuboid *g_cuboids_l18 MACRO_ADDR;
extern Moby *g_moby_pool_start_l18;
extern CameraSystem g_camera_l18 NOT_SDA;
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,float,float,float,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,float,float,float,float,void *,int);
extern void hero_detach_from_object_pal(int);
/* Mover that glides to a waypoint when triggered, carrying the hero with it (PAL: 50 Hz timings). */
void triggered_l18_mover_update_pal(Moby *obj)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    DamoselTriggeredMoverVars *state = obj->pvars;
    float ease;
    vec_copy(old_position, obj->position);
    vec_copy(old_rotation, obj->rot);
    switch ((*((u8 *)(obj)+0x20))) {
    case 0:
        if (state->target_cuboid==-1) {
            obj->flags|=2;
            moby_set_state(obj,4,-1);
            return;
        }
        state->progress=0;
        state->ride.flags|=1;
        vec_copy(state->start_position, obj->position);
        vec_copy(state->start_rotation, obj->rot);
        if (g_level_l18_checkpoint.mobys.gone[state->linked_moby] ||
            ((*((u8 *)(obj)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(obj)+0xB0))+g_current_map_index*16]&128)) ||
            (state->region!=-1 && coll_point_inside_region(g_hero.motion.pos,state->region))) {
            qcopy_nc(obj->position,g_cuboids_l18[state->target_cuboid].position);
            qcopy_nc(obj->rot,g_cuboids_l18[state->target_cuboid].rotation);
            obj->flags|=2;
            if (!(*((u8 *)(state)+0x91))) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!(*((u8 *)(obj)+0xBC)) && !flag_is_third_pending_set(obj) && state->linked_moby!=-1 &&
            (*((u8 *)(&g_moby_pool_start_l18[state->linked_moby])+0x20))!=254 &&
            (*((u8 *)(&g_moby_pool_start_l18[state->linked_moby])+0x20))!=253 &&
            !((*((u8 *)(obj)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(obj)+0xB0))+g_current_map_index*16]&128)) &&
            (state->region==-1 || !coll_point_inside_region(g_hero.motion.pos,state->region))) goto effects;
        if (state->linked_moby_2!=-1) (*((u8 *)(&g_moby_pool_start_l18[state->linked_moby_2])+0xBC))=1;
        if ((*((u8 *)(state)+0x93))) moby_mark_table_entry_flagged((*((u8 *)(obj)+0xB0)));
        moby_set_state(obj,2,-1);
    effects:
        if (!(*((u8 *)(state)+0x91)) && moby_get_hit(obj,0x40000,0)) {
            if (state->linked_moby_2!=-1) (*((u8 *)(&g_moby_pool_start_l18[state->linked_moby_2])+0xBC))=1;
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
        state->progress+=1.0f/(((state->move_frames * 5.0f + 2.0f) * 0.16666667f) * 1.0f);
        if (state->progress>1) state->progress=1;
        ease=1.0f-FastCos(state->progress*PI);
        ease*=0.5f;
        FastVecSub(delta,g_cuboids_l18[state->target_cuboid].position,state->start_position);
        FastVecScale(delta,delta,ease);
        FastVecAdd(obj->position,state->start_position,delta);
        (((Word *)(&obj->rot[2]))->f)=math_move_angle_toward_target(state->start_rotation[2],g_cuboids_l18[state->target_cuboid].rotation[2],ease);
        (((Word *)(&obj->rot[1]))->f)=math_move_angle_toward_target(state->start_rotation[1],g_cuboids_l18[state->target_cuboid].rotation[1],ease);
        (((Word *)obj->rot)->f)=math_move_angle_toward_target(state->start_rotation[0],g_cuboids_l18[state->target_cuboid].rotation[0],ease);
        if (state->progress>=1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (state->linked_moby_2!=-1 && (*((u8 *)(&g_moby_pool_start_l18[state->linked_moby_2])+0xBC))) break;
        if ((*((u8 *)(state)+0x90))) { g_camera_l18.in_water=0; hero_detach_from_object_pal(0); }
        obj->flags|=2;
        break;
    }
    if ((*((u8 *)(obj)+0x20))<3) {
        FastVecSub(delta,obj->position,old_position);
        moby_ride_from_poses(&state->ride,delta,old_rotation,obj->rot);
    }
}
