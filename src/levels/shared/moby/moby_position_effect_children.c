#include "common.h"
#include "pvars/timed_child_effects.h"
#include "structs/moby.h"

extern void euler_rotation_basis(void *, void *);
extern void FastVecScale(void *, void *, float);
extern int FastTweenColor(int, int, float);
extern void moby_set_light_color(void *, int);
extern void vec_unpack_from_word(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void func_002A10E8(void *);

/* Scales the first child by the timer, then places the other three relative to it from their
   stored offsets and rotations; each child takes its colour faded by the same timer. */
void moby_position_effect_children(Moby *obj)
{
    TimedChildEffectsVars *sub = obj->pvars;
    char offset[16] __attribute__((aligned(16)));
    char rotation[16] __attribute__((aligned(16)));
    char **slot;
    char *rotations = (char *)sub + 0x4C;
    char *offsets = (char *)sub + 0x40;
    int i;

    *(unsigned short *)(((char *)sub->child_moby) + 0x34) &= 0xFFFE;
    *(unsigned char *)(((char *)sub->child_moby) + 0x31) = 1;
    *(int *)(((char *)sub->child_moby) + 0x98) = *(int *)(*(int *)(((char *)sub->child_moby) + 0x24) + 0x10);
    euler_rotation_basis(((char *)sub->child_moby) + 0xC0, ((char *)sub->child_moby) + 0xF0);
    FastVecScale(((char *)sub->child_moby) + 0xC0, ((char *)sub->child_moby) + 0xC0, sub->blend);
    FastVecScale(((char *)sub->child_moby) + 0xD0, ((char *)sub->child_moby) + 0xD0, sub->blend);
    moby_set_light_color(sub->child_moby, FastTweenColor(0x80FF8000, sub->handle, sub->blend));
    func_002A10E8(sub->child_moby);
    for (i = 1; i < 4; i++, rotations += 4, offsets += 4) {
        int index = i * 4;
        char *children = &sub->child_moby;
        slot = (char **)(children + index);
        if (*slot != 0) {
            *(unsigned short *)(*slot + 0x34) &= 0xFFFE;
            *(unsigned char *)(*slot + 0x31) = 1;
            *(int *)(*slot + 0x98) = *(int *)(*(int *)(*slot + 0x24) + 0x10);
            vec_unpack_from_word(offset, offsets);
            matrix_mul_vec3(offset, offset, ((char *)sub->child_moby) + 0xC0);
            FastVecAdd(*slot + 0x10, ((char *)sub->child_moby) + 0x10, offset);
            vec_unpack_from_word(rotation, rotations);
            euler_rotation_basis(*slot + 0xC0, rotation);
            multiply_matrix3x3(*slot + 0xC0, ((char *)sub->child_moby) + 0xC0, *slot + 0xC0);
            moby_set_light_color(*slot, FastTweenColor(0x80FF8000, *(int *)((char *)sub + index + 0x30), sub->blend));
            func_002A10E8(*slot);
        }
    }
}
