#include "common.h"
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
#define F14(p,o) (*(float *)((char *)(p)+(o)))
#define I14(p,o) (*(int *)((char *)(p)+(o)))
/* Updates moby class 794. It watches up to five linked mobies, and when all are in the right state it changes its target, counts down, then removes itself and the target. */
void link_watcher_update(Moby *moby) {
    int count=0,i;
    Moby *target=0;
    char *vars=moby->pvars;
    char *links=vars+0x18;
    char *link;
    if(I14(vars,0x10)!=-1) target=g_moby_l06_table[0]+I14(vars,0x10)*256;
    if((unsigned char)moby->mission!=255 && (g_moby_group_flags[(unsigned char)moby->mission+D_001A79F0_gp*16]&128)) goto dispatch;
    if(!(unsigned char)moby->state) goto dispatch;
    { int j; char *scan;
    for(j=0;j<5;j++){ scan=links+j*8;
        if(I14(scan,0)!=-1) {
            char *other=g_moby_l06_table[0]+I14(scan,0)*256;
            if(other && *(short *)(other+0xaa)==*(short *)(scan+4) && (unsigned char)other[0x20]!=254 && (unsigned char)other[0x20]!=253) {
                unsigned short bits=*(unsigned short *)(other+0xb2);
                int n=g_moby_nibble_table[((short)bits>>1)+g_current_map_index[0]*1024];
                if (bits & 1) { if ((n >> 4) & 7) continue; }
                else if (n & 7) continue;
                if(((signed char)scan[6]==-1 || (unsigned char)other[0x20]!=(signed char)scan[6])) count++;
            }
        }
    }
 }
 dispatch:
    switch((unsigned char)moby->state) {
    case 0:
        if(target) {
            *(unsigned short *)(vars+0x14)=(u16)target->oclass;
            F14(vars,0x44)=IntToFloat((unsigned char)(s8)target->alpha);
            if(I14(vars,8)&0x10) qcopy(moby->position,target->position);
            else if(I14(vars,8)&0x40) qcopy(target->position,moby->position);
            if(I14(vars,8)&0x20) qcopy(moby->rot,target->rot);
            else if(I14(vars,8)&0x80) qcopy(target->rot,moby->rot);
        } else STUB_printf(g_str_l06_link_debug_a);
        for(i=0,link=links;i<5;i++,link+=8) {
            if(I14(link,0)!=-1){
                char *base = g_moby_l06_table[0];
                char *other=(char *)(I14(link,0)*256+(s32)base);
                unsigned short uid=*(unsigned short *)(other+0xaa);
                *(unsigned short *)(link+4)=uid;
                STUB_printf(g_str_l06_link_debug_b,((char *)moby-base)>>8,i,I14(link,0),(short)uid);
            } else STUB_printf(g_str_l06_link_debug_c,((char *)moby-g_moby_l06_table[0])>>8,i);
        }
        {
            float size_a=F14(vars,0),size_b=F14(vars,4);
            F14(moby,0x2c)=(size_b>size_a?size_b:size_a)*F14(moby->pclass,0x24);
        }
        moby->state=1;
        moby->flags|=0x100;
        break;
    case 1:
        if(!count){
            if(target && (signed char)vars[0x16]!=-1) target->state=vars[0x16];
            I14(vars,0x40)=I14(vars,0xc);
            moby->state=2;
        }
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 2:
        if(target && !(I14(vars,8)&2)) {
            float remaining=IntToFloat(I14(vars,0x40));
            float total=IntToFloat(I14(vars,0xc));
            target->alpha=FloatToInt(F14(vars,0x44)*remaining/total);
        }
        if(!(I14(vars,8)&4) && target && (signed char)vars[0x17]!=-1 && (unsigned char)(s8)target->state==(signed char)vars[0x17]) moby->state=3;
        if(!(I14(vars,8)&8) && fast_dec_word_timer((int *)(vars+0x40))) moby->state=3;
        moby_hit_inside_rectangle(moby,vars);
        break;
    case 3:
        if(target && !(I14(vars,8)&1)) DeleteMoby(target);
        DeleteMoby(moby);
        return;
    case 4:
        break;
    }
    if(g_current_map_index[0]==13) vec_scale_to_length(moby->rot_rows,moby->rot_rows,0.5f);
}
