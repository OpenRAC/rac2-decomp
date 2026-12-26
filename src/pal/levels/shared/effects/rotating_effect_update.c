#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
typedef struct { unsigned char b[256]; } EffectSlot;
extern EffectSlot *g_moby_l04_pool;
extern int g_game_tick_counter __attribute__((section(".data")));
extern void glow_l04_ring_init_pal(unsigned char *);
extern void *moby_create_at_parent_pose(unsigned char *,void *,float);
extern float FastAddRotations(float,float);
extern void math_update_wrapped_angle_offset(void *,void *,void *,float,float,float);
extern int fast_dec_word_timer(void *);
extern void glow_ring_update_pal(void *);

/* Updates a three-part rotating effect and cycles its highlighted part. */
void rotating_effect_update_pal(unsigned char *moby) {
    unsigned char *vars=*(unsigned char **)(moby + 0x68);
    float delta=0;
    int tick;
    if(*(int *)(vars + 0x10)!=-1) {
        if ((unsigned)(g_moby_l04_pool[*(int *)(vars + 0x10)].b[0x20]-2)>=2) return;
    }
    if(moby[0x20]==0) {
        *(float *)(moby + 0x18)+=0.5f; *(float *)(vars + 0x54)=0; *(int *)(vars + 0)=0;
        *(float *)(vars + 0x58)=*(float *)(moby + 0x18); moby[0x30]=255; *(unsigned short *)(moby + 0x32)=127;
        *(float *)(moby + 0x2C)=*(float *)(*(unsigned char **)(moby + 0x24) + 0x24);
        *(int *)(vars + 4)=0; *(int *)(vars + 8)=0; *(int *)(vars + 12)=0;
        glow_l04_ring_init_pal(moby); moby[0x20]=1;
    }
    if(!*(unsigned char **)(vars + 4))*(unsigned char **)(vars + 4)=moby_create_at_parent_pose(moby,(void *)0xB1C,1.0f);
    if(!*(unsigned char **)(vars + 8))*(unsigned char **)(vars + 8)=moby_create_at_parent_pose(moby,(void *)0xB1D,1.0f);
    if(!*(unsigned char **)(vars + 12))*(unsigned char **)(vars + 12)=moby_create_at_parent_pose(moby,(void *)0xB1E,1.0f);
    if(!*(unsigned char **)(vars + 4)||!*(unsigned char **)(vars + 8)||!*(unsigned char **)(vars + 12))return;
    *(float *)(moby + 0xF8)=FastAddRotations(*(float *)(moby + 0xF8),0.062831864f);
    math_update_wrapped_angle_offset(moby,vars+0x54,&delta,0.01f,0.12566373f,*(float *)(vars + 0x58));
    tick=g_game_tick_counter;
    *(VecQuad *)(*(unsigned char **)(vars + 4) + 0x10)=*(VecQuad *)(moby + 0x10);
    *(VecQuad *)(*(unsigned char **)(vars + 8) + 0x10)=*(VecQuad *)(moby + 0x10);
    *(VecQuad *)(*(unsigned char **)(vars + 12) + 0x10)=*(VecQuad *)(moby + 0x10);
    *(VecQuad *)(*(unsigned char **)(vars + 4) + 0xF0)=*(VecQuad *)(moby + 0xF0);
    *(VecQuad *)(*(unsigned char **)(vars + 8) + 0xF0)=*(VecQuad *)(moby + 0xF0);
    *(VecQuad *)(*(unsigned char **)(vars + 12) + 0xF0)=*(VecQuad *)(moby + 0xF0);
    switch((tick%50)/12) {
    case 0: *(int *)(*(unsigned char **)(vars + 4) + 0x78)=0x804040FF;*(int *)(*(unsigned char **)(vars + 8) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 12) + 0x78)=0x80000040;break;
    case 1: *(int *)(*(unsigned char **)(vars + 4) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 8) + 0x78)=0x804040FF;*(int *)(*(unsigned char **)(vars + 12) + 0x78)=0x80000040;break;
    case 2: *(int *)(*(unsigned char **)(vars + 4) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 8) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 12) + 0x78)=0x804040FF;break;
    case 3: *(int *)(*(unsigned char **)(vars + 4) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 8) + 0x78)=0x80000040;*(int *)(*(unsigned char **)(vars + 12) + 0x78)=0x80000040;break;
    }
    if(fast_dec_word_timer(vars)) {
        *(unsigned short *)(moby + 0x34)&=0xFFBE; *(unsigned short *)(*(unsigned char **)(vars + 4) + 0x34)&=0xFFBE;
        *(unsigned short *)(*(unsigned char **)(vars + 8) + 0x34)&=0xFFBE; *(unsigned short *)(*(unsigned char **)(vars + 12) + 0x34)&=0xFFBE;
        glow_ring_update_pal(moby);
    }else{
        *(unsigned short *)(moby + 0x34)|=0x41; *(unsigned short *)(*(unsigned char **)(vars + 4) + 0x34)|=0x41;
        *(unsigned short *)(*(unsigned char **)(vars + 8) + 0x34)|=0x41; *(unsigned short *)(*(unsigned char **)(vars + 12) + 0x34)|=0x41;
    }
}
