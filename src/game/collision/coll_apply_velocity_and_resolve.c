#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* Resolve up to eight movement/collision steps, preserving the input position.
 * Shared quadword helpers express the real position snapshot and controller clear;
 * the four-float views include the complete sixteen-byte vector writes.
 */

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vec4Q;



extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int fast_dec_word_timer(void *);
extern int coll_resolve_wall_floor(void *, void *);
extern int coll_resolve_object(void *, void *);

/* Retail callers also pass a fourth scratch pointer. This body does not read it;
 * keep the slot explicit so its C interface agrees with those callers.
 */
/* Moves the object by its speed and then pushes it out of walls and objects, trying up to eight times, and updates the speed. */
void coll_apply_velocity_and_resolve(Moby *self, MoveController *ctl, float *target, void *unused_output)
{
    Vec4Q saved;
    Quadword *position = (Quadword *)self->position;
    int changed, i, r;
    float len;

    FastVecAdd(position, position, ctl->velocity);
    qcopy(&saved, position);
    *(int *)&ctl->wall_moby = 0;
    qzero(ctl->wall_point);
    changed = 0;
    for (i = 0; i < 8; i++) {
        r = coll_resolve_wall_floor(self, ctl);
        r |= coll_resolve_object(self, ctl);
        changed |= r;
        if (r == 0)
            break;
    }
    if (changed) {
        FastVecSub(ctl->velocity, self->position, target);
        len = vec_length_xy(ctl->velocity);
        if (ctl->speed < len)
            vec_set_length_xy(ctl->velocity, ctl->velocity, ctl->speed);
        else
            ctl->speed = len;
        if (self->position[2] <= ctl->ground_height) {
            if (self->position[2] < target[2])
                self->position[2] = target[2];
            if (ctl->velocity[2] < 0.0f)
                ctl->velocity[2] = 0.0f;
        }
        if (ctl->speed < ctl->max_speed * 0.5f)
            ctl->blocked_frames += 1;
        else
            fast_dec_word_timer(&ctl->blocked_frames);
    } else {
        fast_dec_word_timer(&ctl->blocked_frames);
    }
    FastVecSub(ctl->last_step, self->position, &saved);
}
