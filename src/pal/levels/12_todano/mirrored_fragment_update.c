#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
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
    u8 *vars=moby->pvars;Moby *tracked=*(u8 **)(vars+0x3C);
    if(tracked && tracked->oclass==0x184 && tracked->state!=254 && tracked->state!=253) {
        moby->flags&=0xFFFC;
        moby->flags|=*(u16 *)(*(u8 **)(vars+0x3C)+0x34)&3;
        switch(moby->state) {
        case 0: moby->state=1; qzero_nc(vars+0x20);break;
        case 1:
            tracked=*(u8 **)(vars+0x3C);
            moby->scale=*(float *)(moby->pclass+0x24)*tracked->scale / *(float *)(tracked->pclass+0x24);
            moby->light=*(u64 *)(*(u8 **)(vars+0x3C)+0x38);break;
        case 2: return;
        default: break;
        case 3:
            FastVecAdd(moby->position,moby->position,vars+0x10);
            FastVecScale(vars+0x10,vars+0x10,0.995f);
            if(coll_test_point(moby->position,0,moby,2.0f)) {
                u8 *hit=g_collision_l12_result.hit;
                if(hit) {
                    int class_id=*(short *)(hit+0xAA);
                    if(class_id==0x191 || class_id==0x184 || class_id==0x185 || class_id==0x186 || class_id==0x187 || class_id==0x188 || class_id==0x189 || class_id==0x18A || class_id==0x18B || class_id==0x18C || class_id==0x18F || class_id==0x190) goto rotate;
                }
                reflect_vector(vars+0x10,vars+0x10,g_collision_l12_result.normal.f);moby->state=4;
            }
rotate:
            moby->rot[0]=FastAddRotations(moby->rot[0],*(float *)(vars+0x30));
            moby->rot[1]=FastAddRotations(moby->rot[1],*(float *)(vars+0x34));
            moby->rot[2]=FastAddRotations(moby->rot[2],*(float *)(vars+0x38));
            *(float *)(vars+0x30)*=0.999f;*(float *)(vars+0x34)*=0.999f;*(float *)(vars+0x38)*=0.999f;
            if(moby->position[0]<10 || moby->position[0]>1013 || moby->position[1]<10 || moby->position[1]>1013 || moby->position[2]<10 || moby->position[2]>1013 || (fast_dec_word_timer(vars+0x40) && !moby->in_view)) {
destroy:
                DeleteMoby(moby);
            }
            break;
        case 4:
            SpawnExplosionEffects_pal(moby,vars+0x10,0,2,4,10,3,16,4,2,9,1,-1,15,1,1,-1,0,0x810001);
            DeleteMoby(moby);break;
        }
    } else goto destroy;
}
