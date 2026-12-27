#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/rotating_effect.h"
#include "structs/vector.h"
#include "game/particles.h"
typedef struct { unsigned char b[256]; } EffectSlot;
extern EffectSlot *g_moby_pool_start_l04;
extern int g_level_frame_count_l04 __attribute__((section(".data")));
extern void glow_ring_init_l04_pal(unsigned char *);
extern void glow_ring_update_pal(void *);

/* Updates a three-part rotating effect and cycles its highlighted part. */
void rotating_effect_update_pal(Moby *m) {
    RotatingEffectVars *s=m->pvars;
    float delta=0;
    int mode;
    if(s->trigger_index!=-1) {
        if ((unsigned)(g_moby_pool_start_l04[s->trigger_index].b[0x20]-2)>=2) return;
    }
    if(m->state==0) {
        m->position[2]+=0.5f; s->phase=0; s->frames=0;
        s->base_height=m->position[2]; m->update_dist=255; m->draw_dist=127;
        m->scale=m->pclass->scale;
        s->first_child=0; s->second_child=0; s->third_child=0;
        glow_ring_init_l04_pal(m); m->state=1;
    }
    if(!s->first_child)s->first_child=moby_create_at_parent_pose(m,(void *)0xB1C,1.0f);
    if(!s->second_child)s->second_child=moby_create_at_parent_pose(m,(void *)0xB1D,1.0f);
    if(!s->third_child)s->third_child=moby_create_at_parent_pose(m,(void *)0xB1E,1.0f);
    if(!s->first_child||!s->second_child||!s->third_child)return;
    m->rot[2]=FastAddRotations(m->rot[2],PAL_SPEED(PER_SEC(DEG(180))));
    moby_bob(m,&s->phase,&delta,0.01f,PAL_SPEED(PER_SEC(DEG(360))),s->base_height);
    mode=g_level_frame_count_l04;
    vec_copy(s->first_child + 0x10, m->position);
    vec_copy(s->second_child + 0x10, m->position);
    vec_copy(s->third_child + 0x10, m->position);
    vec_copy(s->first_child + 0xF0, m->rot);
    vec_copy(s->second_child + 0xF0, m->rot);
    vec_copy(s->third_child + 0xF0, m->rot);
    switch((mode%50)/12) {
    case 0: *(int *)(s->first_child + 0x78)=0x804040FF;*(int *)(s->second_child + 0x78)=0x80000040;*(int *)(s->third_child + 0x78)=0x80000040;break;
    case 1: *(int *)(s->first_child + 0x78)=0x80000040;*(int *)(s->second_child + 0x78)=0x804040FF;*(int *)(s->third_child + 0x78)=0x80000040;break;
    case 2: *(int *)(s->first_child + 0x78)=0x80000040;*(int *)(s->second_child + 0x78)=0x80000040;*(int *)(s->third_child + 0x78)=0x804040FF;break;
    case 3: *(int *)(s->first_child + 0x78)=0x80000040;*(int *)(s->second_child + 0x78)=0x80000040;*(int *)(s->third_child + 0x78)=0x80000040;break;
    }
    if(fast_dec_word_timer(s)) {
        m->flags&=0xFFBE; *(unsigned short *)(s->first_child + 0x34)&=0xFFBE;
        *(unsigned short *)(s->second_child + 0x34)&=0xFFBE; *(unsigned short *)(s->third_child + 0x34)&=0xFFBE;
        glow_ring_update_pal(m);
    }else{
        m->flags|=0x41; *(unsigned short *)(s->first_child + 0x34)|=0x41;
        *(unsigned short *)(s->second_child + 0x34)|=0x41; *(unsigned short *)(s->third_child + 0x34)|=0x41;
    }
}
