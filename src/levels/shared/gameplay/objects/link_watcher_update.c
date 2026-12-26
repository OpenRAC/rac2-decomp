#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LinkWatcherVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 pad_16[0x2A];
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 unk_44;
} LinkWatcherVars;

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
    char *links=(char *)vars+0x18;
    char *link;
    if(vars->unk_10!=-1) target=g_moby_l06_table[0]+vars->unk_10*256;
    if((unsigned char)moby->mission!=MISSION_NONE && (g_moby_group_flags[(unsigned char)moby->mission+D_001A79F0_gp*16]&128)) goto dispatch;
    if(!(unsigned char)moby->state) goto dispatch;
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
 dispatch:
    switch((unsigned char)moby->state) {
    case 0:
        if(target) {
            vars->unk_14=(u16)target->oclass;
            vars->unk_44=IntToFloat((unsigned char)(s8)target->alpha);
            if(vars->unk_08&0x10) qcopy(moby->position,target->position);
            else if(vars->unk_08&0x40) qcopy(target->position,moby->position);
            if(vars->unk_08&0x20) qcopy(moby->rot,target->rot);
            else if(vars->unk_08&0x80) qcopy(target->rot,moby->rot);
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
            float size_a=vars->unk_00,size_b=vars->unk_04;
            moby->scale=(size_b>size_a?size_b:size_a)*moby->pclass->scale;
        }
        moby->state=1;
        moby->flags|=MOBY_OWN_MATRIX;
        break;
    case 1:
        if(!count){
            if(target && (signed char)((char *)vars)[0x16]!=-1) target->state=((char *)vars)[0x16];
            vars->timer=vars->unk_0C;
            moby->state=2;
        }
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 2:
        if(target && !(vars->unk_08&2)) {
            float remaining=IntToFloat(vars->timer);
            float total=IntToFloat(vars->unk_0C);
            target->alpha=FloatToInt(vars->unk_44*remaining/total);
        }
        if(!(vars->unk_08&4) && target && (signed char)((char *)vars)[0x17]!=-1 && (unsigned char)(s8)target->state==(signed char)((char *)vars)[0x17]) moby->state=3;
        if(!(vars->unk_08&8) && fast_dec_word_timer((int *)&vars->timer)) moby->state=3;
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 3:
        if(target && !(vars->unk_08&1)) DeleteMoby(target);
        DeleteMoby(moby);
        return;
    case 4:
        break;
    }
    if(g_current_map_index[0]==13) vec_scale_to_length(moby->rot_rows,moby->rot_rows,0.5f);
}
