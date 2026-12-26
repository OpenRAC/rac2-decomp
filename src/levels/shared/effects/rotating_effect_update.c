#include "common.h"
#include "pvars/rotating_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct { unsigned char b[256]; } EffectSlot;
extern EffectSlot *g_moby_l04_pool;
extern int g_game_tick_counter __attribute__((section(".data")));
extern void glow_l04_ring_init(unsigned char *);
extern void *moby_create_at_parent_pose(unsigned char *,void *,float);
extern float FastAddRotations(float,float);
extern void math_update_wrapped_angle_offset(void *,void *,void *,float,float,float);
extern int fast_dec_word_timer(void *);
extern void glow_ring_update(void *);
/* Updates a three-part rotating effect and cycles its highlighted part. */
void rotating_effect_update(Moby *m) {
    RotatingEffectVars *s=m->pvars;
    float delta=0;
    int mode;
    if(s->trigger_index!=-1) {
        if ((unsigned)(g_moby_l04_pool[s->trigger_index].b[0x20]-2)>=2) return;
    }
    if(m->state==0) {
        m->position[2]+=0.5f; s->phase=0; s->frames=0;
        s->base_height=m->position[2]; m->update_dist=255; m->draw_dist=127;
        m->scale=m->pclass->scale;
        *(int *)&s->first_child=0; *(int *)&s->second_child=0; *(int *)&s->third_child=0;
        glow_l04_ring_init(m); m->state=1;
    }
    if(!s->first_child)s->first_child=moby_create_at_parent_pose(m,(void *)0xB1C,1.0f);
    if(!s->second_child)s->second_child=moby_create_at_parent_pose(m,(void *)0xB1D,1.0f);
    if(!s->third_child)s->third_child=moby_create_at_parent_pose(m,(void *)0xB1E,1.0f);
    if(!s->first_child||!s->second_child||!s->third_child)return;
    m->rot[2]=FastAddRotations(m->rot[2],0.05235988646745682f);
    math_update_wrapped_angle_offset(m,&s->phase,&delta,0.01f,0.10471977293491364f,s->base_height);
    mode=g_game_tick_counter;
    *(VecQuad *)(((unsigned char *)s->first_child) + 0x10)=*(VecQuad *)m->position;
    *(VecQuad *)(((unsigned char *)s->second_child) + 0x10)=*(VecQuad *)m->position;
    *(VecQuad *)(((unsigned char *)s->third_child) + 0x10)=*(VecQuad *)m->position;
    *(VecQuad *)(((unsigned char *)s->first_child) + 0xF0)=*(VecQuad *)m->rot;
    *(VecQuad *)(((unsigned char *)s->second_child) + 0xF0)=*(VecQuad *)m->rot;
    *(VecQuad *)(((unsigned char *)s->third_child) + 0xF0)=*(VecQuad *)m->rot;
    switch((mode%60)/15) {
    case 0: *(int *)(((unsigned char *)s->first_child) + 0x78)=0x804040FF;*(int *)(((unsigned char *)s->second_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->third_child) + 0x78)=0x80000040;break;
    case 1: *(int *)(((unsigned char *)s->first_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->second_child) + 0x78)=0x804040FF;*(int *)(((unsigned char *)s->third_child) + 0x78)=0x80000040;break;
    case 2: *(int *)(((unsigned char *)s->first_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->second_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->third_child) + 0x78)=0x804040FF;break;
    case 3: *(int *)(((unsigned char *)s->first_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->second_child) + 0x78)=0x80000040;*(int *)(((unsigned char *)s->third_child) + 0x78)=0x80000040;break;
    }
    if(fast_dec_word_timer(s)) {
        m->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM); *(unsigned short *)(((unsigned char *)s->first_child) + 0x34)&=0xFFBE;
        *(unsigned short *)(((unsigned char *)s->second_child) + 0x34)&=0xFFBE; *(unsigned short *)(((unsigned char *)s->third_child) + 0x34)&=0xFFBE;
        glow_ring_update(m);
    }else{
        m->flags|=MOBY_HIDDEN | MOBY_NO_ANIM; *(unsigned short *)(((unsigned char *)s->first_child) + 0x34)|=0x41;
        *(unsigned short *)(((unsigned char *)s->second_child) + 0x34)|=0x41; *(unsigned short *)(((unsigned char *)s->third_child) + 0x34)|=0x41;
    }
}
