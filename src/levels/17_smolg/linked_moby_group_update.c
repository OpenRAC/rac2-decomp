#include "common.h"
#include "pvars/smolg_linked_moby.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

/* linked_moby_group_update has a unit of its own: it needs -ffast-math (config/cflags.txt),
 * and its state switch brings a jump table. The link scan counts with an upward
 * index: loop.c turns links[j] into a pointer giv and reverses j into a countdown
 * whose init follows the hoisted -1/0xFE/0xFD constants, as in retail; that order
 * gives the state value a3 and the shared -1 t0. */
extern Moby *g_moby_pool_start_l17;
extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_str_linked_group_debug_a[],g_str_linked_group_debug_b[],g_str_linked_group_debug_c[];
extern void STUB_printf(void *,...);
extern void coll_hit_mobys_inside_box_copy(void *,void *);
typedef struct {int index;short uid;signed char state;u8 pad;} LinkedMobyGroupLink;
/* Counts the linked objects that are still alive, copies position and turn from its
   target, and removes itself when it is finished (moby class 4869). */
void linked_moby_group_update(Moby *obj)
{
    int count=0,i;
    Moby *target=0;
    Moby *other;
    SmolgLinkedMobyVars *vars=obj->pvars;
    LinkedMobyGroupLink *links=(LinkedMobyGroupLink *)vars->links,*link;
    if(vars->linked_moby!=-1) target=&g_moby_pool_start_l17[vars->linked_moby];
    if (obj->mission == MISSION_NONE || !(g_moby_group_flags[obj->mission+g_current_map_index*16]&0x80)) {
        if(obj->state!=0) {
            int j;
            for(j=0;j<5;j++) {
                if(links[j].index!=-1) {
                    other=&g_moby_pool_start_l17[links[j].index];
                    if(other && other->oclass==links[j].uid && other->state!=MOBY_FREE && other->state!=MOBY_DELETED) {
                        if(links[j].state==-1 || other->state!=links[j].state) count++;
                    }
                }
            }
        }
    }
    switch(obj->state) {
    case 0:
        if(target) {
            vars->target_class=target->oclass;
            vars->start_alpha=IntToFloat(target->alpha);
            if(vars->link_flags&0x10) qcopy_nc(obj->position,target->position);
            else if(vars->link_flags&0x40) qcopy_nc(target->position,obj->position);
            if(vars->link_flags&0x20) qcopy_nc(obj->rot,target->rot);
            else if(vars->link_flags&0x80) qcopy_nc(target->rot,obj->rot);
        } else STUB_printf(g_str_linked_group_debug_a);
        for(i=0,link=links;i<5;i++,link++) {
            if(link->index!=-1) {
                link->uid=g_moby_pool_start_l17[link->index].oclass;
                STUB_printf(g_str_linked_group_debug_b,((u8 *)obj-(u8 *)g_moby_pool_start_l17)>>8,i,link->index,(int)link->uid);
            } else STUB_printf(g_str_linked_group_debug_c,((u8 *)obj-(u8 *)g_moby_pool_start_l17)>>8,i);
        }
        obj->scale=(vars->width<vars->height?vars->height:vars->width)*obj->pclass->scale;
        obj->state=1;
        break;
    case 1:
        if(!count) {
            if(target && vars->new_state!=-1) target->state=(u8)vars->new_state;
            vars->timer=vars->duration;
            obj->state=2;
        }
        coll_hit_mobys_inside_box_copy(obj,vars);
        break;
    case 2:
        if(target && !(vars->link_flags&2)) {
            float timer=IntToFloat(vars->timer);
            float total=IntToFloat(vars->duration);
            target->alpha=FloatToInt((vars->start_alpha*timer)/total);
        }
        if(!(vars->link_flags&4)) {
            if(target && vars->watched_state!=-1 && target->state==vars->watched_state) obj->state=3;
        }
        if(!(vars->link_flags&8) && fast_dec_word_timer(&vars->timer)) obj->state=3;
        coll_hit_mobys_inside_box_copy(obj,vars);
        break;
    case 3:
        if(target && !(vars->link_flags&1)) DeleteMoby(target);
        DeleteMoby(obj);
        break;
    case 4:
        break;
    }
}
