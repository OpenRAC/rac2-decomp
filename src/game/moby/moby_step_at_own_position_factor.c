#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"

/* Measured partial C views; original types and object ownership are unknown. */


/* Runs the movement step on an object using its own position and the given factor. */
int moby_step_at_own_position_factor(Moby *owner, float factor)
{
    return moby_step_controller(owner, owner->position, factor);
}


extern CollisionHit g_collision_hit;

/* Looks for ground under the object and stores what it found (slope, ground object, surface) in the controller. */
void coll_find_ground_below_object(Moby *self, MoveController *ctl, float factor)
{
    Vec4 v, t;
    CollisionHit *data;
    int hit;

    qcopy(&v, self->position);
    v.f[2] = v.f[2] + (ctl->max_step_up + 0.1f);
    if (factor != 0.0f) {
        qcopy(&t, self->position);
        t.f[2] = t.f[2] - factor;
    } else {
        qcopy(&t, self->position);
        t.f[2] = t.f[2] - (ctl->max_step_down + 0.1f);
    }
    hit = CollLine(&v, &t, 0, self, 0);
    if (hit) {
        data = &g_collision_hit;
        ctl->ground_height = data->point.f[2];
        ctl->ground_moby = data->moby;
        *(void * *)&ctl->ground_shape = (void *)data->surface;
        ctl->ground_material = GetCollHitMaterial();
        vec_scale_to_length(ctl->ground_normal, data->normal.i, 1.0f);
    } else {
        ctl->ground_height = 0.0f;
        ctl->ground_moby = 0;
        *(void * *)&ctl->ground_shape = 0;
        ctl->ground_material = -1;
        vec_clear_128(ctl->ground_normal);
    }
}


/* Checks the ground object under the controller against the object and sets a flag if they touch. */
void coll_check_ground_object_touch(Moby *first, MoveController *second) {
    Moby *target = second->ground_moby;
    if ((void *)target != 0 && moby_transform_point_and_rotation_by_parent(first, target, first->position, first->rot, first->position, first->rot) != 0)
        second->result |= 0x40;
}

/* Returns the movement controller of an object. */
MoveController *moby_get_controller(Moby *moby) { return ((MobyBlocks *)moby->pvars)->move; }
