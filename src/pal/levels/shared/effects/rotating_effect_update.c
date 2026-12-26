#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/rotating_effect.h"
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
void rotating_effect_update_pal(Moby *moby) {
    RotatingEffectVars *vars=moby->pvars;
    float delta=0;
    int tick;
    if(vars->unk_10!=-1) {
        if ((unsigned)(g_moby_l04_pool[vars->unk_10].b[0x20]-2)>=2) return;
    }
    if(moby->state==0) {
        moby->position[2]+=0.5f; vars->phase=0; vars->unk_00=0;
        vars->base_height=moby->position[2]; moby->update_dist=255; moby->draw_dist=127;
        moby->scale=*(float *)((unsigned char *)moby->pclass + 0x24);
        *(int *)&vars->unk_04=0; *(int *)&vars->unk_08=0; *(int *)&vars->unk_0C=0;
        glow_l04_ring_init_pal(moby); moby->state=1;
    }
    if(!vars->unk_04)vars->unk_04=moby_create_at_parent_pose(moby,(void *)0xB1C,1.0f);
    if(!vars->unk_08)vars->unk_08=moby_create_at_parent_pose(moby,(void *)0xB1D,1.0f);
    if(!vars->unk_0C)vars->unk_0C=moby_create_at_parent_pose(moby,(void *)0xB1E,1.0f);
    if(!vars->unk_04||!vars->unk_08||!vars->unk_0C)return;
    moby->rot[2]=FastAddRotations(moby->rot[2],0.062831864f);
    math_update_wrapped_angle_offset(moby,&vars->phase,&delta,0.01f,0.12566373f,vars->base_height);
    tick=g_game_tick_counter;
    *(VecQuad *)(vars->unk_04 + 0x10)=*(VecQuad *)moby->position;
    *(VecQuad *)(vars->unk_08 + 0x10)=*(VecQuad *)moby->position;
    *(VecQuad *)(vars->unk_0C + 0x10)=*(VecQuad *)moby->position;
    *(VecQuad *)(vars->unk_04 + 0xF0)=*(VecQuad *)moby->rot;
    *(VecQuad *)(vars->unk_08 + 0xF0)=*(VecQuad *)moby->rot;
    *(VecQuad *)(vars->unk_0C + 0xF0)=*(VecQuad *)moby->rot;
    switch((tick%50)/12) {
    case 0: *(int *)(vars->unk_04 + 0x78)=0x804040FF;*(int *)(vars->unk_08 + 0x78)=0x80000040;*(int *)(vars->unk_0C + 0x78)=0x80000040;break;
    case 1: *(int *)(vars->unk_04 + 0x78)=0x80000040;*(int *)(vars->unk_08 + 0x78)=0x804040FF;*(int *)(vars->unk_0C + 0x78)=0x80000040;break;
    case 2: *(int *)(vars->unk_04 + 0x78)=0x80000040;*(int *)(vars->unk_08 + 0x78)=0x80000040;*(int *)(vars->unk_0C + 0x78)=0x804040FF;break;
    case 3: *(int *)(vars->unk_04 + 0x78)=0x80000040;*(int *)(vars->unk_08 + 0x78)=0x80000040;*(int *)(vars->unk_0C + 0x78)=0x80000040;break;
    }
    if(fast_dec_word_timer(vars)) {
        moby->flags&=0xFFBE; *(unsigned short *)(vars->unk_04 + 0x34)&=0xFFBE;
        *(unsigned short *)(vars->unk_08 + 0x34)&=0xFFBE; *(unsigned short *)(vars->unk_0C + 0x34)&=0xFFBE;
        glow_ring_update_pal(moby);
    }else{
        moby->flags|=0x41; *(unsigned short *)(vars->unk_04 + 0x34)|=0x41;
        *(unsigned short *)(vars->unk_08 + 0x34)|=0x41; *(unsigned short *)(vars->unk_0C + 0x34)|=0x41;
    }
}
