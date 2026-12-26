#include "names.h"
/* func_PAL_L18_0043ECA0, the PAL copy of func_L18_00439960: the same C, where rename func_002ABBB8 becomes func_PAL_002AC718; rename func_002B0A68 becomes func_PAL_002B15D8; rename func_L18_002CFF48 becomes func_PAL_L18_002CFE30; expr 0.083333336f becomes 0.10000001f; wrap F(state,0x84) (({e}) * 5.0f + 2.0f) * 0.16666667f; wrap ((F(state,0x84)) * 5.0f + 2.0f) * 0.16666667f (({e}) * . */
#include "common.h"
#include "pvars/damosel_triggered_mover.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

#define B(p,o) (*((u8 *)(p)+(o)))
/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
extern int g_current_map_index;
extern u8 g_moby_group_flags[];
typedef struct { u8 prefix[0x464]; u8 flags[0]; } FlagTable;
extern FlagTable g_trigger_l18_flags;
typedef struct { u8 prefix[0x30]; float position[4]; u8 middle[0x30]; float rotation[4]; } Transform;
extern Transform *g_waypoint_table MACRO_ADDR;
extern u8 *g_moby_l18_table;
extern int g_hero_l18_attached_flag NOT_SDA;
extern void moby_set_state(void *,int,int);
extern int coll_point_inside_region(void *,int);
extern void DeleteMoby(void *);
extern int flag_is_third_pending_set(void *),flag_set_first_pending(void *);
extern void moby_mark_table_entry_flagged(int);
extern void *moby_get_hit(void *,int,int);
extern void FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,float,float,float,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,float,float,float,float,void *,int);
extern int PlayMobySound(int,int,void *);
extern float FastCos(float),math_move_angle_toward_target(float,float,float);
extern void hero_detach_from_object_pal(int),mat_combine_and_store(void *,void *,void *,void *);
/* Mover that glides to a waypoint when triggered, carrying the hero with it (PAL: 50 Hz timings). */
void triggered_l18_mover_update_pal(Moby *obj)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    DamoselTriggeredMoverVars *state = obj->pvars;
    float ease;
    *(VecQuad *)old_position = *(VecQuad *)obj->position;
    *(VecQuad *)old_rotation = *(VecQuad *)obj->rot;
    switch (B((u8 *)obj,0x20)) {
    case 0:
        if (state->target_cuboid==-1) {
            obj->flags|=2;
            moby_set_state(obj,4,-1);
            return;
        }
        state->progress=0;
        state->ride.flags|=1;
        *(VecQuad *)state->start_position = *(VecQuad *)obj->position;
        *(VecQuad *)state->start_rotation = *(VecQuad *)obj->rot;
        if (g_trigger_l18_flags.flags[state->linked_moby] ||
            (B((u8 *)obj,0xB0)!=255 && B((u8 *)state,0x92) && (g_moby_group_flags[B((u8 *)obj,0xB0)+g_current_map_index*16]&128)) ||
            (state->region!=-1 && coll_point_inside_region(&g_hero.motion,state->region))) {
            qcopy_nc(obj->position,g_waypoint_table[state->target_cuboid].position);
            qcopy_nc(obj->rot,g_waypoint_table[state->target_cuboid].rotation);
            obj->flags|=2;
            if (!B((u8 *)state,0x91)) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!B((u8 *)obj,0xBC) && !flag_is_third_pending_set(obj) && state->linked_moby!=-1 &&
            B(g_moby_l18_table+state->linked_moby*256,0x20)!=254 &&
            B(g_moby_l18_table+state->linked_moby*256,0x20)!=253 &&
            !(B((u8 *)obj,0xB0)!=255 && B((u8 *)state,0x92) && (g_moby_group_flags[B((u8 *)obj,0xB0)+g_current_map_index*16]&128)) &&
            (state->region==-1 || !coll_point_inside_region(&g_hero.motion,state->region))) goto effects;
        if (state->linked_moby_2!=-1) B(g_moby_l18_table+state->linked_moby_2*256,0xBC)=1;
        if (B((u8 *)state,0x93)) moby_mark_table_entry_flagged(B((u8 *)obj,0xB0));
        moby_set_state(obj,2,-1);
    effects:
        if (!B((u8 *)state,0x91) && moby_get_hit(obj,0x40000,0)) {
            if (state->linked_moby_2!=-1) B(g_moby_l18_table+state->linked_moby_2*256,0xBC)=1;
            FastVecAdd(delta,obj->rot_rows[1],obj->rot_rows[2]);
            vec_scale_to_length(delta,delta,0.10000001f);
            FastVecAdd(offset,obj->position,obj->rot_rows[2]);
            SpawnExplosionEffects_pal(obj,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris_pal(obj,31,3,6,3,6,delta,255);
            obj->flags|=1;
            B((u8 *)obj,0x31)=0;
            obj->collision=0;
            if (obj->oclass==0x10ED) PlayMobySound(0,0,obj);
            if (B((u8 *)state,0x93)) moby_mark_table_entry_flagged(B((u8 *)obj,0xB0));
            moby_set_state(obj,2,-1);
        }
        B((u8 *)obj,0xA8)=255;
        break;
    case 2:
        if (flag_set_first_pending(obj) && (obj->oclass==0xEDB || obj->oclass==0x1146)) PlayMobySound(0,0,obj);
        state->progress+=1.0f/((((state->move_frames) * 5.0f + 2.0f) * 0.16666667f) * 1.0f);
        if (state->progress>1) state->progress=1;
        ease=1.0f-FastCos(state->progress*3.1415927f);
        ease*=0.5f;
        FastVecSub(delta,g_waypoint_table[state->target_cuboid].position,state->start_position);
        FastVecScale(delta,delta,ease);
        FastVecAdd(obj->position,state->start_position,delta);
        (((Word *)(&obj->rot[2]))->f)=math_move_angle_toward_target(state->start_rotation[2],g_waypoint_table[state->target_cuboid].rotation[2],ease);
        (((Word *)(&obj->rot[1]))->f)=math_move_angle_toward_target(state->start_rotation[1],g_waypoint_table[state->target_cuboid].rotation[1],ease);
        (((Word *)(obj->rot))->f)=math_move_angle_toward_target(state->start_rotation[0],g_waypoint_table[state->target_cuboid].rotation[0],ease);
        if (state->progress>=1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (state->linked_moby_2!=-1 && B(g_moby_l18_table+state->linked_moby_2*256,0xBC)) break;
        if (B((u8 *)state,0x90)) { g_hero_l18_attached_flag=0; hero_detach_from_object_pal(0); }
        obj->flags|=2;
        break;
    }
    if (B((u8 *)obj,0x20)<3) {
        FastVecSub(delta,obj->position,old_position);
        mat_combine_and_store(&state->ride,delta,old_rotation,obj->rot);
    }
}
