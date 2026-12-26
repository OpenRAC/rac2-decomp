#include "common.h"
#include "structs/moby.h"
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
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
void mirrored_fragment_update(Moby *object) {
    u8 *data=object->pvars;Moby *tracked=*(u8 **)(data+0x3C);
    if(tracked && tracked->oclass==0x184 && tracked->state!=254 && tracked->state!=253) {
        object->flags&=0xFFFC;
        object->flags|=*(u16 *)(*(u8 **)(data+0x3C)+0x34)&3;
        switch(object->state) {
        case 0: object->state=1; qzero_nc(data+0x20);break;
        case 1:
            tracked=*(u8 **)(data+0x3C);
            object->scale=*(float *)(object->pclass+0x24)*tracked->scale / *(float *)(tracked->pclass+0x24);
            object->light=*(u64 *)(*(u8 **)(data+0x3C)+0x38);break;
        case 2: return;
        default: break;
        case 3:
            FastVecAdd(object->position,object->position,data+0x10);
            FastVecScale(data+0x10,data+0x10,0.995f);
            if(coll_test_point(object->position,0,object,2.0f)) {
                u8 *hit=g_collision_l12_result.hit;
                if(hit) {
                    int type=*(short *)(hit+0xAA);
                    if(type==0x191 || type==0x184 || type==0x185 || type==0x186 || type==0x187 || type==0x188 || type==0x189 || type==0x18A || type==0x18B || type==0x18C || type==0x18F || type==0x190) goto rotate;
                }
                reflect_vector(data+0x10,data+0x10,g_collision_l12_result.normal.f);object->state=4;
            }
rotate:
            object->rot[0]=FastAddRotations(object->rot[0],*(float *)(data+0x30));
            object->rot[1]=FastAddRotations(object->rot[1],*(float *)(data+0x34));
            object->rot[2]=FastAddRotations(object->rot[2],*(float *)(data+0x38));
            *(float *)(data+0x30)*=0.999f;*(float *)(data+0x34)*=0.999f;*(float *)(data+0x38)*=0.999f;
            if(object->position[0]<10 || object->position[0]>1013 || object->position[1]<10 || object->position[1]>1013 || object->position[2]<10 || object->position[2]>1013 || (fast_dec_word_timer(data+0x40) && !object->in_view)) {
destroy:
                DeleteMoby(object);
            }
            break;
        case 4:
            SpawnExplosionEffects(object,data+0x10,0,2,4,10,3,16,4,2,9,1,-1,15,1,1,-1,0,0x810001);
            DeleteMoby(object);break;
        }
    } else goto destroy;
}
