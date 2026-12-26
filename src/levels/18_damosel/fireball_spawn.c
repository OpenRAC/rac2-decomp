#include "common.h"
#include "pvars/damosel_triggered_mover.h"
#include "pvars/fireball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void vec_add_transformed_or_copy(char *,char *,char *);
extern float fast_arc_tan(float,float);
extern void func_002A0F48(char *);
extern unsigned short g_fireball_lifetime_frames __attribute__((sda));
extern float g_fireball_size_factor __attribute__((sda));

/* Creates a bouncing fireball (moby class 3998) at a position with a given direction, owner and strength, and returns it. */
char *fireball_spawn(int owner, char *position, char *velocity, int value, float scale, float extra)
{
    Moby *object = CreateMoby(0xf9e /* moby class 3998 */);
    FireballVars *state;
    float angle;
    float size_factor;
    unsigned short timer;
    if (object != 0) {
        state = object->pvars;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->in_view = 1;
        object->state = 0;
        *(int *)&state->owner = owner;
        *(VecQuad *)object->position = *(VecQuad *)position;
        *(VecQuad *)state->velocity = *(VecQuad *)velocity;
        timer = g_fireball_lifetime_frames;
        state->velocity[3] = scale;
        state->frames_left = value;
        state->life = timer;
        state->bounces = 0;
        *(int *)object->rot = 0;
        *(int *)&object->rot[1] = 0;
        angle = fast_arc_tan(*(float *)velocity, *(float *)(velocity+4));
        object->rot[2] = angle;
        state->damage = extra;
        size_factor = g_fireball_size_factor;
        object->scale = object->scale * size_factor;
        func_002A0F48(object);
    }
    return object;
}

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
extern void SpawnExplosionEffects(void *,void *,void *,float,float,float,float,float,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_masked_debris(void *,int,float,float,float,float,void *,int);
extern int PlayMobySound(int,int,void *);
extern float FastCos(float),math_move_angle_toward_target(float,float,float);
extern void hero_detach_from_object(int),mat_combine_and_store(void *,void *,void *,void *);
/* Updates a mover (moby class 4333): it waits for a trigger or a hit, then glides smoothly to its target spot and turn, and flags a linked object when done. */
void triggered_l18_mover_update(Moby *obj)
{
    float oldpos[4] __attribute__((aligned(16)));
    float oldrot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    DamoselTriggeredMoverVars *state = obj->pvars;
    float ease;
    *(VecQuad *)oldpos = *(VecQuad *)obj->position;
    *(VecQuad *)oldrot = *(VecQuad *)obj->rot;
    switch ((*(&obj->state))) {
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
            ((*(&obj->mission))!=255 && (*((u8 *)((u8 *)state)+0x92)) && (g_moby_group_flags[(*(&obj->mission))+g_current_map_index*16]&128)) ||
            (state->region!=-1 && coll_point_inside_region(&g_hero.motion,state->region))) {
            qcopy_nc(obj->position,g_waypoint_table[state->target_cuboid].position);
            qcopy_nc(obj->rot,g_waypoint_table[state->target_cuboid].rotation);
            obj->flags|=2;
            if (!(*((u8 *)((u8 *)state)+0x91))) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!(*(&obj->command)) && !flag_is_third_pending_set(obj) && state->linked_moby!=-1 &&
            (*((u8 *)(g_moby_l18_table+state->linked_moby*256)+0x20))!=254 &&
            (*((u8 *)(g_moby_l18_table+state->linked_moby*256)+0x20))!=253 &&
            !((*(&obj->mission))!=255 && (*((u8 *)((u8 *)state)+0x92)) && (g_moby_group_flags[(*(&obj->mission))+g_current_map_index*16]&128)) &&
            (state->region==-1 || !coll_point_inside_region(&g_hero.motion,state->region))) goto effects;
        if (state->linked_moby_2!=-1) (*((u8 *)(g_moby_l18_table+state->linked_moby_2*256)+0xBC))=1;
        if ((*((u8 *)((u8 *)state)+0x93))) moby_mark_table_entry_flagged((*(&obj->mission)));
        moby_set_state(obj,2,-1);
    effects:
        if (!(*((u8 *)((u8 *)state)+0x91)) && moby_get_hit(obj,0x40000,0)) {
            if (state->linked_moby_2!=-1) (*((u8 *)(g_moby_l18_table+state->linked_moby_2*256)+0xBC))=1;
            FastVecAdd(delta,obj->rot_rows[1],obj->rot_rows[2]);
            vec_scale_to_length(delta,delta,1.0f/12.0f);
            FastVecAdd(offset,obj->position,obj->rot_rows[2]);
            SpawnExplosionEffects(obj,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris(obj,31,3,6,3,6,delta,255);
            obj->flags|=1;
            (*(&obj->in_view))=0;
            obj->collision=0;
            if (obj->oclass==0x10ED /* moby class 4333 */) PlayMobySound(0,0,obj);
            if ((*((u8 *)((u8 *)state)+0x93))) moby_mark_table_entry_flagged((*(&obj->mission)));
            moby_set_state(obj,2,-1);
        }
        (*(&obj->hit_slot))=255;
        break;
    case 2:
        if (flag_set_first_pending(obj) && (obj->oclass==0xEDB /* moby class 3803 */ || obj->oclass==0x1146 /* moby class 4422 */)) PlayMobySound(0,0,obj);
        state->progress+=1.0f/ state->move_frames;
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
        if (state->linked_moby_2!=-1 && (*((u8 *)(g_moby_l18_table+state->linked_moby_2*256)+0xBC))) break;
        if ((*((u8 *)((u8 *)state)+0x90))) { g_hero_l18_attached_flag=0; hero_detach_from_object(0); }
        obj->flags|=2;
        break;
    }
    if ((*(&obj->state))<3) {
        FastVecSub(delta,obj->position,oldpos);
        mat_combine_and_store(&state->ride,delta,oldrot,obj->rot);
    }
}
