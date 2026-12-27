#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/mirrored_fragment.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern CollisionHit g_collision_hit_l12;

/* Mirrors its linked object, then moves and destroys the detached fragment. */
void mirrored_fragment_update_pal(Moby *object) {
    MirroredFragmentVars *data=object->pvars;Moby *tracked=data->tracked;
    if(tracked && tracked->oclass==MOBY_CLASS_UNMARKED_COUNTED_TARGET && tracked->state!=MOBY_FREE && tracked->state!=MOBY_DELETED) {
        object->flags&=~(MOBY_HIDDEN | MOBY_NO_UPDATE);
        object->flags|=data->tracked->flags&3;
        switch(object->state) {
        case 0: object->state=1; qzero_nc(data->velocity);break;
        case 1:
            tracked=data->tracked;
            object->scale=object->pclass->scale*tracked->scale / tracked->pclass->scale;
            object->light=data->tracked->light;break;
        case 2: return;
        default: break;
        case 3:
            FastVecAdd(object->position,object->position,data->direction);
            FastVecScale(data->direction,data->direction,0.995f);
            if(coll_test_point(object->position,0,object,2.0f)) {
                Moby *hit=g_collision_hit_l12.moby;
                if(hit) {
                    int type=hit->oclass;
                    if(type==0x191 || type==0x184 || type==0x185 || type==0x186 || type==0x187 || type==0x188 || type==0x189 || type==0x18A || type==0x18B || type==0x18C || type==0x18F || type==0x190) goto rotate;
                }
                reflect_vector(data->direction,data->direction,g_collision_hit_l12.normal.f);object->state=4;
            }
rotate:
            object->rot[0]=FastAddRotations(object->rot[0],data->spin_x);
            object->rot[1]=FastAddRotations(object->rot[1],data->spin_y);
            object->rot[2]=FastAddRotations(object->rot[2],data->spin_z);
            data->spin_x*=0.999f;data->spin_y*=0.999f;data->spin_z*=0.999f;
            if(object->position[0]<10 || object->position[0]>1013 || object->position[1]<10 || object->position[1]>1013 || object->position[2]<10 || object->position[2]>1013 || (fast_dec_word_timer(&data->frames_left) && !object->in_view)) {
destroy:
                DeleteMoby(object);
            }
            break;
        case 4:
            SpawnExplosionEffects_pal(object,data->direction,0,2,4,10,3,16,4,2,9,1,-1,15,1,1,-1,0,0x810001);
            DeleteMoby(object);break;
        }
    } else goto destroy;
}
