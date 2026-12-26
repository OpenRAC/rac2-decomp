#include "common.h"
#include "pvars/linked.h"
#include "structs/moby.h"

/* func_L17_0041F478 has a unit of its own: retail's max.s needs -ffast-math, and its jump table
   is this unit's only .rodata. */

/* A linked-entity row: entity index, the UID it had when linked, and an optional state that
   breaks the link. */
typedef struct { int index; short uid; signed char state; unsigned char pad; } Link;
extern char *entity_base_abs[] __asm__("D_L17_001B2C1C") __attribute__((sda));
extern int g_current_map_index SDATA(D_001A79F0);
extern char *entity_base_gp SDATA(D_L17_001B2C1C);
extern unsigned char g_moby_group_flags[],g_moby_nibble_table[];
extern char g_str_l17_link_debug_a[],g_str_l17_link_debug_b[],g_str_l17_link_debug_c[];
extern int flag_is_third_pending_set(void *),fast_dec_word_timer(void *),FloatToInt(float);
extern void moby_set_flag_bit(void *,int),DeleteMoby(void *),coll_hit_mobys_inside_box(void *,void *);
extern float IntToFloat(int);
extern void STUB_printf(char *,...);
/* Tracks up to five linked entities, syncs the target's position/rotation, and steps the
   target's timed state. */
void UpdateLinkedMobyController(Moby *moby)
{
    LinkedVars *vars=moby->pvars;
    Moby *target;
    Link *row=(Link *)(vars->links),*link;
    int active,id,bits,half;
    float factor;
    if(vars->sound!=-1) {
        Moby *linked=entity_base_abs[0]+(vars->target_index<<8);
        linked->state=2;
        if(!flag_is_third_pending_set(moby)) {
            unsigned short flags=moby->flags;
            moby->collision=0;
            moby->in_view=0;
            moby->flags=flags|0x41;
            return;
        }
        vars->sound=-1;
        moby_set_flag_bit(moby,0);
        linked->state=1;
    }
    active=0;
    target=0;
    if(vars->target_index!=-1)target=(unsigned char *)entity_base_abs[0]+(vars->target_index<<8);
    if((moby->mission==MISSION_NONE || !(g_moby_group_flags[moby->mission+(g_current_map_index<<4)]&0x80)) && moby->state!=0) {
        int i;
        link=row;
        for(i=0;i<5;++i,++link) {
            if(link->index==-1)continue;
            {
                Moby *linked=entity_base_gp+(link->index<<8);
                if(flag_is_third_pending_set(moby))continue;
                if (!(!linked || linked->oclass!=link->uid || linked->state==0xfe || linked->state==0xfd)) {
                    id=(unsigned short)linked->uid;
                    half=(short)id;
                    bits=g_moby_nibble_table[(half>>1)+(g_current_map_index<<10)];
                    if(id&1)bits=(bits>>4)&7;else bits&=7;
                    if (!bits) {
                        ++active;
                        if(link->state==-1)continue;
                        if(linked->state!=link->state)continue;
                    }
                }
            }
            active=0;
        }
    }
    switch(moby->state) {
    case 0:
        if(target) {
            vars->target_class=(u16)target->oclass;
            vars->start_alpha=IntToFloat(target->alpha);
            if(vars->flags&0x10)qcopy(moby->position,target->position);
            else if(vars->flags&0x40)qcopy(target->position,moby->position);
            if(vars->flags&0x20)qcopy(moby->rot,target->rot);
            else if(vars->flags&0x80)qcopy(target->rot,moby->rot);
        } else STUB_printf(g_str_l17_link_debug_a);
        { int i; unsigned char *diag;
        for(diag=(unsigned char *)row,i=0;i<5;++i,diag+=8) {
            if(*(int *)diag!=-1) {
                char *base=entity_base_abs[0];
                unsigned int offset=*(int *)diag<<8;
                Moby *linked=(offset+(unsigned int)base);
                *(unsigned short *)(diag+4)=(unsigned short)linked->oclass;
                STUB_printf(g_str_l17_link_debug_b,((char *)moby-base)>>8,i,*(int *)diag,*(short *)(diag+4));
            } else STUB_printf(g_str_l17_link_debug_c,((char *)moby-entity_base_abs[0])>>8,i);
        }
        }
        { float factor=moby->pclass->scale;
        float width=vars->width,height=vars->height;
        moby->state=1;
        moby->scale=(height>width?height:width)*factor; }
        break;
    case 1:
        if(!active) {
            if(target && vars->new_state!=-1)target->state=(unsigned char)vars->new_state;
            vars->timer=vars->duration;
            moby->state=2;
        }
        coll_hit_mobys_inside_box(moby,vars);
        break;
    case 2:
        if(target && !(vars->flags&2)) {
            factor=IntToFloat(vars->timer);
            factor=vars->start_alpha*factor/IntToFloat(vars->duration);
            target->alpha=FloatToInt(factor);
        }
        if(!(vars->flags&4) && target && vars->watched_state!=-1 && target->state==vars->watched_state)moby->state=3;
        if(!(vars->flags&8) && fast_dec_word_timer(&vars->timer))moby->state=3;
        coll_hit_mobys_inside_box(moby,vars);
        break;
    case 3:
        if(target && !(vars->flags&1))DeleteMoby(target);
        DeleteMoby(moby);
        break;
    case 4:
        break;
    }
}
