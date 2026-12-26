#include "common.h"
#include "pvars/link_watcher.h"
#include "structs/moby.h"

extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern void vec_scale_to_length(void *,void *,float);
extern char *g_moby_l06_table[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern int D_001A79F0_gp SDATA(D_001A79F0);
extern unsigned char g_moby_group_flags[], g_moby_nibble_table[];
extern char g_str_l06_link_debug_a[],g_str_l06_link_debug_b[],g_str_l06_link_debug_c[];
extern void STUB_printf(char *,...);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void moby_hit_inside_rectangle(void *,void *);
/* Updates moby class 794. It watches up to five linked mobies, and when all are in the right state it changes its target, counts down, then removes itself and the target. */
void link_watcher_update(Moby *moby) {
    int count=0,i;
    Moby *target=0;
    LinkWatcherVars *vars=moby->pvars;
    char *links=vars->links;
    char *link;
    if(vars->linked_moby!=-1) target=g_moby_l06_table[0]+vars->linked_moby*256;
    if ((unsigned char)moby->mission == MISSION_NONE || !(g_moby_group_flags[(unsigned char)moby->mission+D_001A79F0_gp*16]&128)) {
        if ((unsigned char)moby->state) {
            { int j; char *scan;
            for(j=0;j<5;j++){ scan=links+j*8;
                if(*(int *)((u8 *)scan + 0)!=-1) {
                    Moby *other=g_moby_l06_table[0]+*(int *)((u8 *)scan + 0)*256;
                    if(other && other->oclass==*(short *)(scan+4) && (unsigned char)(char)other->state!=MOBY_FREE && (unsigned char)(char)other->state!=MOBY_DELETED) {
                        unsigned short bits=(unsigned short)other->uid;
                        int n=g_moby_nibble_table[((short)bits>>1)+g_current_map_index[0]*1024];
                        if (bits & 1) { if ((n >> 4) & 7) continue; }
                        else if (n & 7) continue;
                        if(((signed char)scan[6]==-1 || (unsigned char)(char)other->state!=(signed char)scan[6])) count++;
                    }
                }
            }
         }
        }
    }
    switch((unsigned char)moby->state) {
    case 0:
        if(target) {
            vars->target_class=(u16)target->oclass;
            vars->start_alpha=IntToFloat((unsigned char)(s8)target->alpha);
            if(vars->flags&0x10) qcopy(moby->position,target->position);
            else if(vars->flags&0x40) qcopy(target->position,moby->position);
            if(vars->flags&0x20) qcopy(moby->rot,target->rot);
            else if(vars->flags&0x80) qcopy(target->rot,moby->rot);
        } else STUB_printf(g_str_l06_link_debug_a);
        for(i=0,link=links;i<5;i++,link+=8) {
            if(*(int *)((u8 *)link + 0)!=-1){
                char *base = g_moby_l06_table[0];
                Moby *other=(*(int *)((u8 *)link + 0)*256+(s32)base);
                unsigned short uid=(unsigned short)other->oclass;
                *(unsigned short *)(link+4)=uid;
                STUB_printf(g_str_l06_link_debug_b,((char *)moby-base)>>8,i,*(int *)((u8 *)link + 0),(short)uid);
            } else STUB_printf(g_str_l06_link_debug_c,((char *)moby-g_moby_l06_table[0])>>8,i);
        }
        {
            float size_a=vars->width,size_b=vars->height;
            moby->scale=(size_b>size_a?size_b:size_a)*moby->pclass->scale;
        }
        moby->state=1;
        moby->flags|=MOBY_OWN_MATRIX;
        break;
    case 1:
        if(!count){
            if(target && (signed char)vars->new_state!=-1) target->state=vars->new_state;
            vars->timer=vars->duration;
            moby->state=2;
        }
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 2:
        if(target && !(vars->flags&2)) {
            float remaining=IntToFloat(vars->timer);
            float total=IntToFloat(vars->duration);
            target->alpha=FloatToInt(vars->start_alpha*remaining/total);
        }
        if(!(vars->flags&4) && target && (signed char)vars->watched_state!=-1 && (unsigned char)(s8)target->state==(signed char)vars->watched_state) moby->state=3;
        if(!(vars->flags&8) && fast_dec_word_timer((int *)&vars->timer)) moby->state=3;
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 3:
        if(target && !(vars->flags&1)) DeleteMoby(target);
        DeleteMoby(moby);
        return;
    case 4:
        break;
    }
    if(g_current_map_index[0]==13) vec_scale_to_length(moby->rot_rows,moby->rot_rows,0.5f);
}
