#include "common.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "structs/moby.h"

extern CollisionHit g_collision_hit_l00;
extern int g_spherical_world_l00[] __attribute__((sda));
extern int coll_test_point(void *, int, void *, float);

/* Pushes a moving object out of walls and slides its speed along the wall it hit. */
void coll_object_with_walls(Moby *object)
{
    float normal[4],projection[4],remaining[4];
    char *data=object->pvars;
    void *position=object->position;
    int collided;
    collided = coll_test_point(position, 0, (void *)(int)g_hero.moby, 0.25f);
    if (collided) {
        qcopy(position,&g_collision_hit_l00.pushed.q);
        if(g_spherical_world_l00[0]) {
            float dot;
            char *vector=data+0x30;
            FastVecSub(normal,g_hero.motion.gravity_point,position);
            vec_scale_to_length(normal,normal,1.0f);
            dot=FastVecDot(normal,(float *)vector);
            FastVecScale(projection,normal,dot);
            FastVecSub(remaining,vector,projection);
            reflect_vector(vector,remaining,&g_collision_hit_l00.normal.q);
            FastVecAdd(vector,vector,projection);
        } else {
            float vertical=*(float *)(data+0x38);
            *(float *)(data+0x38)=0;
            reflect_vector(data+0x30,data+0x30,&g_collision_hit_l00.normal.q);
            *(float *)(data+0x38)=vertical;
        }
    }
}
