#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselTriggeredMoverVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 angle_70;
    /* 0x74 */ f32 angle_74;
    /* 0x78 */ f32 angle_78;
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x4];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} DamoselTriggeredMoverVars;

extern void vec_add_transformed_or_copy(char *,char *,char *);
extern float fast_arc_tan(float,float);
extern void func_002A0F48(char *);
extern unsigned short g_fireball_lifetime_frames __attribute__((sda));
extern float g_fireball_size_factor __attribute__((sda));

/* Creates a bouncing fireball (moby class 3998) at a position with a given direction, owner and strength, and returns it. */
char *fireball_spawn(int owner, char *position, char *velocity, int value, float scale, float extra)
{
    char *object = CreateMoby(0xf9e /* moby class 3998 */);
    char *state;
    float angle;
    float size_factor;
    unsigned short timer;
    if (object != 0) {
        state = *(char **)(object + 0x68);
        *(unsigned char *)(object + 0x30) = 0xff;
        *(short *)(object + 0x32) = 0xff;
        object[0x31] = 1;
        object[0x20] = 0;
        *(int *)(state + 0x24) = owner;
        *(VecQuad *)(object + 0x10) = *(VecQuad *)position;
        *(VecQuad *)(state + 0x10) = *(VecQuad *)velocity;
        timer = g_fireball_lifetime_frames;
        *(float *)(state + 0x1c) = scale;
        *(int *)(state + 0x20) = value;
        *(short *)(state + 0x28) = timer;
        *(short *)(state + 0x2a) = 0;
        *(int *)(object + 0xf0) = 0;
        *(int *)(object + 0xf4) = 0;
        angle = fast_arc_tan(*(float *)velocity, *(float *)(velocity+4));
        *(float *)(object + 0xf8) = angle;
        *(float *)(state + 0x30) = extra;
        size_factor = g_fireball_size_factor;
        *(float *)(object + 0x2c) = *(float *)(object + 0x2c) * size_factor;
        func_002A0F48(object);
    }
    return object;
}

#define B(p,o) (*((u8 *)(p)+(o)))
/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
#define R(p,o) (((Word *)((u8 *)(p)+(o)))->f)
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
    switch (B(obj,0x20)) {
    case 0:
        if (state->unk_80==-1) {
            *(u16 *)((u8 *)obj + 0x34)|=2;
            moby_set_state(obj,4,-1);
            return;
        }
        state->unk_88=0;
        state->unk_5C|=1;
        *(VecQuad *)state->unk_60 = *(VecQuad *)obj->position;
        *(VecQuad *)&state->angle_70 = *(VecQuad *)obj->rot;
        if (g_trigger_l18_flags.flags[state->unk_8C] ||
            (B(obj,0xB0)!=255 && B((u8 *)state,0x92) && (g_moby_group_flags[B(obj,0xB0)+g_current_map_index*16]&128)) ||
            (state->unk_98!=-1 && coll_point_inside_region(&g_hero.motion,state->unk_98))) {
            qcopy_nc(obj->position,g_waypoint_table[state->unk_80].position);
            qcopy_nc(obj->rot,g_waypoint_table[state->unk_80].rotation);
            *(u16 *)((u8 *)obj + 0x34)|=2;
            if (!B((u8 *)state,0x91)) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!B(obj,0xBC) && !flag_is_third_pending_set(obj) && state->unk_8C!=-1 &&
            B(g_moby_l18_table+state->unk_8C*256,0x20)!=254 &&
            B(g_moby_l18_table+state->unk_8C*256,0x20)!=253 &&
            !(B(obj,0xB0)!=255 && B((u8 *)state,0x92) && (g_moby_group_flags[B(obj,0xB0)+g_current_map_index*16]&128)) &&
            (state->unk_98==-1 || !coll_point_inside_region(&g_hero.motion,state->unk_98))) goto effects;
        if (state->unk_94!=-1) B(g_moby_l18_table+state->unk_94*256,0xBC)=1;
        if (B((u8 *)state,0x93)) moby_mark_table_entry_flagged(B(obj,0xB0));
        moby_set_state(obj,2,-1);
    effects:
        if (!B((u8 *)state,0x91) && moby_get_hit(obj,0x40000,0)) {
            if (state->unk_94!=-1) B(g_moby_l18_table+state->unk_94*256,0xBC)=1;
            FastVecAdd(delta,obj->rot_rows[1],obj->rot_rows[2]);
            vec_scale_to_length(delta,delta,1.0f/12.0f);
            FastVecAdd(offset,obj->position,obj->rot_rows[2]);
            SpawnExplosionEffects(obj,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris(obj,31,3,6,3,6,delta,255);
            *(u16 *)((u8 *)obj + 0x34)|=1;
            B(obj,0x31)=0;
            *(int *)((u8 *)obj + 0x98)=0;
            if (obj->oclass==0x10ED /* moby class 4333 */) PlayMobySound(0,0,obj);
            if (B((u8 *)state,0x93)) moby_mark_table_entry_flagged(B(obj,0xB0));
            moby_set_state(obj,2,-1);
        }
        B(obj,0xA8)=255;
        break;
    case 2:
        if (flag_set_first_pending(obj) && (obj->oclass==0xEDB /* moby class 3803 */ || obj->oclass==0x1146 /* moby class 4422 */)) PlayMobySound(0,0,obj);
        state->unk_88+=1.0f/ state->unk_84;
        if (state->unk_88>1) state->unk_88=1;
        ease=1.0f-FastCos(state->unk_88*3.1415927f);
        ease*=0.5f;
        FastVecSub(delta,g_waypoint_table[state->unk_80].position,state->unk_60);
        FastVecScale(delta,delta,ease);
        FastVecAdd(obj->position,state->unk_60,delta);
        R(obj,0xF8)=math_move_angle_toward_target(state->angle_78,g_waypoint_table[state->unk_80].rotation[2],ease);
        R(obj,0xF4)=math_move_angle_toward_target(state->angle_74,g_waypoint_table[state->unk_80].rotation[1],ease);
        R(obj,0xF0)=math_move_angle_toward_target(state->angle_70,g_waypoint_table[state->unk_80].rotation[0],ease);
        if (state->unk_88>=1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (state->unk_94!=-1 && B(g_moby_l18_table+state->unk_94*256,0xBC)) break;
        if (B((u8 *)state,0x90)) { g_hero_l18_attached_flag=0; hero_detach_from_object(0); }
        *(u16 *)((u8 *)obj + 0x34)|=2;
        break;
    }
    if (B(obj,0x20)<3) {
        FastVecSub(delta,obj->position,oldpos);
        mat_combine_and_store((u8 *)state+0x20,delta,oldrot,obj->rot);
    }
}
