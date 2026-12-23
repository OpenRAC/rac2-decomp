/* func_L17_003E8A58 (964 bytes, Smolg). A FAKEMATCH unit (owner rulings, 13 November 2026;
 * config/fakematch.tsv): a `register` local and a no-code copy chain of the 1.0 stored to
 * state->f30, which local-alloc ties into one quantity that keeps $f2 busy as in retail. It
 * builds with tools/compiler/transformers/l17_rules.py and -frac2-keep-user-copies. */
#include "common.h"
typedef int Q __attribute__((mode(TI)));
typedef union { Q q; float f[4]; } Vec;
typedef struct FighterState {
    u8 pad0[0x26];
    u16 f26;
    u8 f28;
    u8 f29;
    u8 pad2A[0x6];
    float f30;
    u8 f34;
    u8 pad35[0x13];
    u8 f48;
    u8 pad49[0x1];
    u8 f4A;
    u8 pad4B[0x25];
    u8 f70;
    u8 f71;
    u8 pad72[0x3];
    u8 f75;
    u8 f76;
    u8 f77;
    u8 pad78[0x4];
    float f7C;
    float f80;
    float f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    short f98;
    u8 pad9A[0x2];
    float f9C;
    float fA0;
    u8 padA4[0x4];
    int fA8;
    u8 padAC[0xC];
    float fB8;
    u8 padBC[0x10];
    u8 fCC;
    u8 fCD;
    u8 fCE;
    u8 fCF;
    u8 padD0[0x2];
    u8 fD2;
    u8 fD3;
    u8 padD4[0x1];
    u8 fD5;
    u8 padD6[0x3A];
    float f110;
    u8 pad114[0x4];
    float f118;
    float f11C;
    float f120;
    u8 pad124[0x18];
    float f13C;
    u8 pad140[0x8];
    int f148;
    int f14C;
    u8 pad150[0x100];
    int f250;
    u8 pad254[0x42C];
    int f680;
    int path_index;
    u8 pad688[0x16];
    short f69E;
    u8 pad6A0[0x4];
    int f6A4;
    u8 pad6A8[0x10];
    int platform_index;
    u8 pad6BC[0x4];
    Vec start_position;
    u8 pad6D0[0x18];
    int f6E8;
    int f6EC;
    u8 pad6F0[0x10];
    float f700;
    u8 pad704[0x1C];
    char * claim_slot;
    u8 pad724[0xC];
    int f730;
    u8 pad734[0x10];
    char * f744;
    u8 pad748[0x8];
    int route_node_count;

} FighterState;
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
#define H(p,o) (*(short *)((char *)(p)+(o)))
#define U(p,o) (*(u8 *)((char *)(p)+(o)))
extern char *g_moby_l17_pool;
extern float g_snapper_init_value __attribute__((sda)),g_snapper_float_param_c __attribute__((sda)),g_snapper_init_value_b __attribute__((sda));
extern char g_tether_origin_pos[];
extern int FloatToInt(float);
extern void moby_mark_spawned(void *);
extern void moby_set_state(void *,int,int);
extern int path_build_route_nodes(void *,int,void *,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern char *part_find_owned_effect_slot(void *,u32,int);
extern int moby_apply_damage_to_object(void *,void *,int);
extern int weapon_select_aim_target(void *,int,void *,int,float,float);
/* Sets up the snapper's pvars and starting state on its first run. On every run it then updates
   the ground check when near the tether, applies incoming damage and picks an aim target. */
void snapper_init_state_check_hits(char *moby)
{
    FighterState *pvars=(FighterState *)P(moby,0x68);
    char *hit_record;
    int platform_index;
    float vf80;
    float vf84;
    float vf94;
    float vf7C;
    float vf88;
    float vf8C;
    float vf9C;
    float vf700;
    float vfB8;
    float vf90;
    int vf14C;
    float vfA0;
    float vf11C;
    float vf120;
    float vf13C;
    float vf30;
    float vf118;float e48;int v;
    if(!U(moby,0x20)) {register float t;float o1, o2, o3, o4, o5, o6; /* FAKEMATCH: `register` keeps t live to the end of its scope (-frac2-register-scope, retail's $f20); no-code copy chain of the 1.0 for state->f30 (tied in local-alloc, deleted by reload); its quantity holds $f2 over the init window like retail */int c1,c7,cE,cD,c8,c9,c3,c20,c12,c4,c6,c60;
        F(moby,0x2c)=F(P(moby,0x24),0x24)*0.85f;
        platform_index=pvars->platform_index;
        if((unsigned)(platform_index+1)>=2) F(moby,0x18)=F(g_moby_l17_pool+platform_index*256,0x18)+1.4f;
        pvars->start_position.q=*(Q *)(moby+0x10);
        pvars->f110=g_snapper_init_value;
        pvars->start_position.f[3]=F(moby,0xf8);pvars->f6E8=0;pvars->f6EC=0;
t=15.0f;pvars->f48=FloatToInt(t);pvars->f4A=FloatToInt(12.8f);
/*BEGIN*/
o1=1.0f; /* FAKEMATCH: see o1..o6 */
c1=1;
c7=7;
cE=14;
pvars->f70=cE;
c20=20;
cD=13;
pvars->f71=cD;
c4=4;
c8=8;
c9=9;
c12=12;
pvars->f76=c8;
pvars->f29=c1;
pvars->f75=c7;
pvars->f77=c9;
o2=o1; /* FAKEMATCH: chain copy */
vf80=g_snapper_float_param_c*0.016666668f;
vf90=g_snapper_init_value;
vf94=vf90+0.1f;
pvars->fD3=c12;
pvars->f80=vf80;
pvars->f84=0.00416666688f;
pvars->f94=vf94;
c6=6;
vf700=(float)pvars->f34;
pvars->fCC=c7;
pvars->fCF=c9; /* FAKEMATCH: moved before fCD/fCE (sched1 position for c9 span; sched2 restores retail order with -frac2-sched2-qi-store-offset) */
c3=3;
pvars->fCD=c20;
pvars->fCE=c4;
pvars->fD2=c6;
pvars->fD5=c1;
o3=o2; /* FAKEMATCH: chain copy */
pvars->fA8=c3;
o4=o3; /* FAKEMATCH: chain copy */
pvars->f7C=0.333333343f;
pvars->f88=0.00833333377f;
c60=60;
pvars->f8C=0.00138888892f;
pvars->f9C=0.4f;
vf14C=pvars->path_index;
pvars->f700=vf700;
pvars->f26=c60;
pvars->fB8=0.01f;
pvars->f90=vf90;
pvars->f14C=vf14C;
o5=o4; /* FAKEMATCH: chain copy */
pvars->fA0=40.0f;
e48=g_snapper_init_value_b;
pvars->f11C=e48;
o6=o5; /* FAKEMATCH: chain copy */
pvars->f120=1.308997035f;
pvars->f13C=0.01111111138f;
pvars->f148|=16;
pvars->f28=c3;
pvars->f30=o6; /* FAKEMATCH: end of the 1.0 chain */
pvars->f118=e48;
pvars->f98=0;
/*END*/
        if(pvars->f680==-1 || pvars->path_index==-1) {moby_mark_spawned(moby);return;}
        
        if((unsigned)(pvars->platform_index+1)<2) moby_set_state(moby,3,0);else moby_set_state(moby,1,5);
        pvars->f730=1;pvars->claim_slot=pvars->f744;
        if(pvars->f744) I(pvars->f744,0)=-1;
        pvars->route_node_count=path_build_route_nodes(moby,pvars->path_index,(char *)pvars+0x280,32);
    }
    if(U(moby,0x31) && fast_vec_dist(moby+16,g_tether_origin_pos)<24.0f) {moby_update_ground_check(moby);U(moby,0x6f)=22;}
    hit_record=part_find_owned_effect_slot(moby,0x10000,1);
    if(hit_record && P(hit_record,0x20) && (H(P(hit_record,0x20),0xaa)==0x31a /* moby class 794 */ || H(P(hit_record,0x20),0xaa)==0x1256 /* moby class 4694 */ || H(P(hit_record,0x20),0xaa)==0x1305 /* moby class 4869 */)) goto impact;
    if(U(moby,0x20)!=1) moby_apply_damage_to_object(moby,(char *)pvars+0x60,0);
    goto damage;
impact:
    if(hit_record) U(moby,0xa8)=255;
damage:;
    pvars->f69E=weapon_select_aim_target(moby,pvars->f680,0,0,0.0f,0.0f);
    pvars->f6A4=pvars->f250;
}
