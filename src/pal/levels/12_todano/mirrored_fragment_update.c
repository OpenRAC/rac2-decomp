#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MirroredFragmentUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ void *tracked;
} MirroredFragmentUpdateVars;

extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern int coll_test_point(void *,int,void *,float);
extern void reflect_vector(void *,void *,void *);
extern int fast_dec_word_timer(void *);
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
extern Collision g_collision_l12_result;
extern float FastAddRotations(float,float);
extern void DeleteMoby(void *);

/* Mirrors its linked object, then moves and destroys the detached fragment. */
void mirrored_fragment_update_pal(Moby *moby) {
    MirroredFragmentUpdateVars *vars=moby->pvars;Moby *tracked=vars->tracked;
    if(tracked && tracked->oclass==0x184 && tracked->state!=MOBY_FREE && tracked->state!=MOBY_DELETED) {
        moby->flags&=~(MOBY_HIDDEN | MOBY_NO_UPDATE);
        moby->flags|=*(u16 *)(((u8 *)vars->tracked)+0x34)&3;
        switch(moby->state) {
        case 0: moby->state=1; qzero_nc((u8 *)vars+0x20);break;
        case 1:
            tracked=vars->tracked;
            moby->scale=moby->pclass->scale*tracked->scale / tracked->pclass->scale;
            moby->light=*(u64 *)(((u8 *)vars->tracked)+0x38);break;
        case 2: return;
        default: break;
        case 3:
            FastVecAdd(moby->position,moby->position,vars->unk_10);
            FastVecScale(vars->unk_10,vars->unk_10,0.995f);
            if(coll_test_point(moby->position,0,moby,2.0f)) {
                u8 *hit=g_collision_l12_result.hit;
                if(hit) {
                    int class_id=*(short *)(hit+0xAA);
                    if(class_id==0x191 || class_id==0x184 || class_id==0x185 || class_id==0x186 || class_id==0x187 || class_id==0x188 || class_id==0x189 || class_id==0x18A || class_id==0x18B || class_id==0x18C || class_id==0x18F || class_id==0x190) goto rotate;
                }
                reflect_vector(vars->unk_10,vars->unk_10,g_collision_l12_result.normal.f);moby->state=4;
            }
rotate:
            moby->rot[0]=FastAddRotations(moby->rot[0],vars->unk_30);
            moby->rot[1]=FastAddRotations(moby->rot[1],vars->unk_34);
            moby->rot[2]=FastAddRotations(moby->rot[2],vars->unk_38);
            vars->unk_30*=0.999f;vars->unk_34*=0.999f;vars->unk_38*=0.999f;
            if(moby->position[0]<10 || moby->position[0]>1013 || moby->position[1]<10 || moby->position[1]>1013 || moby->position[2]<10 || moby->position[2]>1013 || (fast_dec_word_timer((u8 *)vars+0x40) && !moby->in_view)) {
destroy:
                DeleteMoby(moby);
            }
            break;
        case 4:
            SpawnExplosionEffects_pal(moby,vars->unk_10,0,2,4,10,3,16,4,2,9,1,-1,15,1,1,-1,0,0x810001);
            DeleteMoby(moby);break;
        }
    } else goto destroy;
}
