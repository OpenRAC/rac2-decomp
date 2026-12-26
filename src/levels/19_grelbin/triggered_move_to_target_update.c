#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggeredVars {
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
} TriggeredVars;

typedef int TI128 __attribute__((mode(TI)));
#define B(p,o) (*((u8 *)(p)+(o)))
/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
#define R(p,o) (((Word *)((u8 *)(p)+(o)))->f)
extern int g_current_map_index;
extern u8 g_moby_group_flags[];
typedef struct { u8 prefix[0x464]; u8 flags[0]; } FlagTable;
extern FlagTable g_trigger_active_table;
typedef struct { u8 prefix[0x30]; float position[4]; u8 middle[0x30]; float rotation[4]; } Transform;
extern Transform *g_linked_object_table MACRO_ADDR;
extern u8 *g_moby_l19_array;
extern int g_hero_l19_attached_flag NOT_SDA;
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
/* Waits for a trigger or a hit, then smoothly moves and turns the object to a target spot, and removes it or leaves it there. */
void triggered_move_to_target_update(Moby *moby)
{
    float oldpos[4] __attribute__((aligned(16)));
    float oldrot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    TriggeredVars *vars = moby->pvars;
    float ease;
    *(TI128 *)oldpos = *(TI128 *)moby->position;
    *(TI128 *)oldrot = *(TI128 *)moby->rot;
    switch (B(moby,0x20)) {
    case 0:
        if (vars->unk_80==-1) {
            *(u16 *)((u8 *)moby + 0x34)|=2;
            moby_set_state(moby,4,-1);
            return;
        }
        vars->unk_88=0;
        vars->unk_5C|=1;
        *(TI128 *)vars->unk_60 = *(TI128 *)moby->position;
        *(TI128 *)&vars->angle_70 = *(TI128 *)moby->rot;
        if (g_trigger_active_table.flags[vars->unk_8C] ||
            (B(moby,0xB0)!=255 && B((u8 *)vars,0x92) && (g_moby_group_flags[B(moby,0xB0)+g_current_map_index*16]&128)) ||
            (vars->unk_98!=-1 && coll_point_inside_region(&g_hero.motion,vars->unk_98))) {
            qcopy_nc(moby->position,g_linked_object_table[vars->unk_80].position);
            qcopy_nc(moby->rot,g_linked_object_table[vars->unk_80].rotation);
            *(u16 *)((u8 *)moby + 0x34)|=2;
            if (!B((u8 *)vars,0x91)) { DeleteMoby(moby); return; }
            moby_set_state(moby,3,-1);
        } else moby_set_state(moby,1,-1);
        break;
    case 1:
        if (!B(moby,0xBC) && !flag_is_third_pending_set(moby) && vars->unk_8C!=-1 &&
            B(g_moby_l19_array+vars->unk_8C*256,0x20)!=254 &&
            B(g_moby_l19_array+vars->unk_8C*256,0x20)!=253 &&
            !(B(moby,0xB0)!=255 && B((u8 *)vars,0x92) && (g_moby_group_flags[B(moby,0xB0)+g_current_map_index*16]&128)) &&
            (vars->unk_98==-1 || !coll_point_inside_region(&g_hero.motion,vars->unk_98))) goto effects;
        if (vars->unk_94!=-1) B(g_moby_l19_array+vars->unk_94*256,0xBC)=1;
        if (B((u8 *)vars,0x93)) moby_mark_table_entry_flagged(B(moby,0xB0));
        moby_set_state(moby,2,-1);
    effects:
        if (!B((u8 *)vars,0x91) && moby_get_hit(moby,0x40000,0)) {
            if (vars->unk_94!=-1) B(g_moby_l19_array+vars->unk_94*256,0xBC)=1;
            FastVecAdd(delta,moby->rot_rows[1],moby->rot_rows[2]);
            vec_scale_to_length(delta,delta,1.0f/12.0f);
            FastVecAdd(offset,moby->position,moby->rot_rows[2]);
            SpawnExplosionEffects(moby,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris(moby,31,3,6,3,6,delta,255);
            *(u16 *)((u8 *)moby + 0x34)|=1;
            B(moby,0x31)=0;
            *(int *)((u8 *)moby + 0x98)=0;
            if (moby->oclass==0x10ED /* moby class 4333 */) PlayMobySound(0,0,moby);
            if (B((u8 *)vars,0x93)) moby_mark_table_entry_flagged(B(moby,0xB0));
            moby_set_state(moby,2,-1);
        }
        B(moby,0xA8)=255;
        break;
    case 2:
        if (flag_set_first_pending(moby) && (moby->oclass==0xEDB /* moby class 3803 */ || moby->oclass==0x1146 /* moby class 4422 */)) PlayMobySound(0,0,moby);
        vars->unk_88+=1.0f/ vars->unk_84;
        if (vars->unk_88>1) vars->unk_88=1;
        ease=1.0f-FastCos(vars->unk_88*3.1415927f);
        ease*=0.5f;
        FastVecSub(delta,g_linked_object_table[vars->unk_80].position,vars->unk_60);
        FastVecScale(delta,delta,ease);
        FastVecAdd(moby->position,vars->unk_60,delta);
        R(moby,0xF8)=math_move_angle_toward_target(vars->angle_78,g_linked_object_table[vars->unk_80].rotation[2],ease);
        R(moby,0xF4)=math_move_angle_toward_target(vars->angle_74,g_linked_object_table[vars->unk_80].rotation[1],ease);
        R(moby,0xF0)=math_move_angle_toward_target(vars->angle_70,g_linked_object_table[vars->unk_80].rotation[0],ease);
        if (vars->unk_88>=1) moby_set_state(moby,3,-1);
        break;
    case 3:
        if (vars->unk_94!=-1 && B(g_moby_l19_array+vars->unk_94*256,0xBC)) break;
        if (B((u8 *)vars,0x90)) { g_hero_l19_attached_flag=0; hero_detach_from_object(0); }
        *(u16 *)((u8 *)moby + 0x34)|=2;
        break;
    }
    if (B(moby,0x20)<3) {
        FastVecSub(delta,moby->position,oldpos);
        mat_combine_and_store((u8 *)vars+0x20,delta,oldrot,moby->rot);
    }
}
