#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
extern void anim_start_blended_pal(char *, int, int, int);
extern int coll_process_hit(void *, float, int, char *, void *);
extern CollisionHit g_collision_hit_l06;

/* Runs the shared pickup test: when the object is in the given state and the draw is inside the window, aims at the target and, on a hit with the expected tag, hands over to the next state. */
void actor_try_pickup_transition_pal(Moby *obj, float lo, Moby *self, float hi, int kind, int sub, float scale, float reach, float range,
                       int anim, int link, int next, void *tag)
{
    float dir[4] __attribute__((aligned(16)));
    char aim[0x30] __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    float roll = moby_get_anim_value(obj);
    char *vec;

    if (obj->state == kind && obj->seq == sub && lo < roll && roll < hi) {
        vec = self->rot_rows[0];
        vec_scale_to_length(dir, vec, scale);
        dir[2] = 1.0f;
        make_hit_descriptor(aim, obj, 1, dir, reach);
        moby_transform_joint_to_world(obj, 0, probe);
        if (coll_process_hit(probe, range, 0x21, obj, aim) != 0 && (void *)g_collision_hit_l06.moby == tag) {
            FastVecScale(vec, vec, -1.0f);
            self->rot_rows[0][2] = -PAL_SPEED(0.05f);
            if (obj->next_seq != anim)
                anim_start_blended_pal(obj, anim, link, 5);
            obj->state = next;
        }
    }
}
