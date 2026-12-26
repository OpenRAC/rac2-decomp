#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgLinkedMobyVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s8 unk_16;
    /* 0x17 */ s8 unk_17;
    /* 0x18 */ u8 pad_18[0x28];
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 unk_44;
} SmolgLinkedMobyVars;

/* func_L17_00420A50 has a unit of its own: it needs -ffast-math (config/cflags.txt),
 * and its state switch brings a jump table. The link scan counts with an upward
 * index: loop.c turns links[j] into a pointer giv and reverses j into a countdown
 * whose init follows the hoisted -1/0xFE/0xFD constants, as in retail; that order
 * gives the state value a3 and the shared -1 t0. */
extern u8 *g_moby_l17_pool;
extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_str_linked_group_debug_a[],g_str_linked_group_debug_b[],g_str_linked_group_debug_c[];
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void STUB_printf(void *,...);
extern int fast_dec_word_timer(void *);
extern void coll_hit_mobys_inside_box_copy(void *,void *);
extern void DeleteMoby(void *);
typedef struct {int index;short uid;signed char state;u8 pad;} Link;
/* Counts the linked objects that are still alive, copies position and turn from its
   target, and removes itself when it is finished (moby class 4869). */
void linked_moby_group_update(Moby *obj)
{
    int count=0,i;
    Moby *target=0;
    Moby *other;
    SmolgLinkedMobyVars *vars=obj->pvars;
    Link *links=(Link *)((u8 *)vars+0x18),*link;
    if(vars->unk_10!=-1) target=g_moby_l17_pool+vars->unk_10*256;
    if(obj->mission!=MISSION_NONE && (g_moby_group_flags[obj->mission+g_current_map_index*16]&0x80)) goto dispatch;
    if(obj->state!=0) {
        int j;
        for(j=0;j<5;j++) {
            if(links[j].index!=-1) {
                other=g_moby_l17_pool+links[j].index*256;
                if(other && other->oclass==links[j].uid && other->state!=MOBY_FREE && other->state!=MOBY_DELETED) {
                    if(links[j].state==-1 || other->state!=links[j].state) count++;
                }
            }
        }
    }
dispatch:
    switch(obj->state) {
    case 0:
        if(target) {
            vars->unk_14=target->oclass;
            vars->unk_44=IntToFloat(target->alpha);
            if(vars->unk_08&0x10) qcopy_nc(obj->position,target->position);
            else if(vars->unk_08&0x40) qcopy_nc(target->position,obj->position);
            if(vars->unk_08&0x20) qcopy_nc(obj->rot,target->rot);
            else if(vars->unk_08&0x80) qcopy_nc(target->rot,obj->rot);
        } else STUB_printf(g_str_linked_group_debug_a);
        for(i=0,link=links;i<5;i++,link++) {
            if(link->index!=-1) {
                link->uid=*(short *)((u8 *)(g_moby_l17_pool+link->index*256) + 0xAA);
                STUB_printf(g_str_linked_group_debug_b,((u8 *)obj-g_moby_l17_pool)>>8,i,link->index,(int)link->uid);
            } else STUB_printf(g_str_linked_group_debug_c,((u8 *)obj-g_moby_l17_pool)>>8,i);
        }
        obj->scale=(vars->unk_00<vars->unk_04?vars->unk_04:vars->unk_00)*obj->pclass->scale;
        obj->state=1;
        break;
    case 1:
        if(!count) {
            if(target && vars->unk_16!=-1) target->state=(u8)vars->unk_16;
            vars->timer=vars->unk_0C;
            obj->state=2;
        }
        coll_hit_mobys_inside_box_copy(obj,vars);
        break;
    case 2:
        if(target && !(vars->unk_08&2)) {
            float timer=IntToFloat(vars->timer);
            float total=IntToFloat(vars->unk_0C);
            target->alpha=FloatToInt((vars->unk_44*timer)/total);
        }
        if(!(vars->unk_08&4)) {
            if(target && vars->unk_17!=-1 && target->state==vars->unk_17) obj->state=3;
        }
        if(!(vars->unk_08&8) && fast_dec_word_timer(&vars->timer)) obj->state=3;
        coll_hit_mobys_inside_box_copy(obj,vars);
        break;
    case 3:
        if(target && !(vars->unk_08&1)) DeleteMoby(target);
        DeleteMoby(obj);
        break;
    case 4:
        break;
    }
}
