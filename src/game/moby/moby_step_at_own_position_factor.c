#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* Measured partial C views; original types and object ownership are unknown. */

extern int moby_step_controller(u8 *owner, u8 *input, float factor);

/* Runs the movement step on an object using its own position and the given factor. */
int moby_step_at_own_position_factor(u8 *owner, float factor)
{
    return moby_step_controller(owner, owner + 0x10, factor);
}


/* func_002B52A0 is defined in 002B52A0-g8.c. */

/* func_002B5678 is defined in 002B5678-copy.c. */

/* func_002B5828 is matched in 002B5828.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vec4Q;

extern char g_collision_hit[];
extern int CollLine(void *, void *, int, void *, const void *);
extern int GetCollHitMaterial(void);
extern void vec_scale_to_length(char *, char *, float);
extern void vec_clear_128(void *);

/* Looks for ground under the object and stores what it found (slope, ground object, surface) in the controller. */
void coll_find_ground_below_object(char *self, MoveController *ctl, float factor)
{
    Vec4Q v, t;
    char *data;
    int hit;

    qcopy(&v, self + 0x10);
    v.f[2] = v.f[2] + (ctl->max_step_up + 0.1f);
    if (factor != 0.0f) {
        qcopy(&t, self + 0x10);
        t.f[2] = t.f[2] - factor;
    } else {
        qcopy(&t, self + 0x10);
        t.f[2] = t.f[2] - (ctl->max_step_down + 0.1f);
    }
    hit = CollLine(&v, &t, 0, self, 0);
    if (hit) {
        data = g_collision_hit;
        ctl->ground_height = *(float *)(data + 0x28);
        ctl->ground_moby = *(void **)(data + 0x18);
        *(void * *)&ctl->ground_shape = *(void **)(data + 0x1C);
        ctl->ground_material = GetCollHitMaterial();
        vec_scale_to_length(ctl->ground_normal, data + 0x40, 1.0f);
    } else {
        ctl->ground_height = 0.0f;
        ctl->ground_moby = 0;
        *(void * *)&ctl->ground_shape = 0;
        ctl->ground_material = -1;
        vec_clear_128(ctl->ground_normal);
    }
}

extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);

/* Checks the ground object under the controller against the object and sets a flag if they touch. */
void coll_check_ground_object_touch(char *first, MoveController *second) {
    void *target = second->ground_moby;
    if (target != 0 && moby_transform_point_and_rotation_by_parent(first, target, first + 0x10, first + 0xF0, first + 0x10, first + 0xF0) != 0)
        second->result |= 0x40;
}

/* Returns the movement controller of an object. */
void *moby_get_controller(Moby *moby) { return ((MobyBlocks *)moby->pvars)->move; }


/* func_002B5E48 is matched in 002B5E48.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_002B5EF8 is matched in 002B5EF8.c (built with -g). */


/* func_002B60B0 is matched in 002B60B0.c. */

