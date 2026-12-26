#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int TI128 __attribute__((mode(TI)));

typedef union { TI128 quad; float values[4]; } ResidentVector;
extern void euler_to_matrix(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Moves the object the hero is holding to a spot just in front of the hero. */
void hero_place_held_object_in_front(void)
{
    ResidentVector offset;
    TI128 matrix[4];
    Hero *resident = &g_hero;
    if (*(short *)((char *)(u8 *)resident + 0x6BC) != 0 && resident->rail_switching == 0) {
        resident->moby->rot[1] = resident->unk_6B0;
        offset.quad = 0;
        offset.values[2] = 2.0f;
        euler_to_matrix(matrix, resident->moby->rot);
        transform_vector(&offset, &offset, matrix);
        FastVecAdd(resident->moby->position, resident->motion.pos, &offset);
    }
}
