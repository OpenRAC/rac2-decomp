#include "common.h"
#include "structs/moby.h"

/* The grouped quadword copy: the R5900 lq/sq pair with both addresses in registers. */
typedef int Rac2TI128 __attribute__((mode(TI)));


extern int part_alloc_effect_slot(void *a0, void *a1, float f12, float f13, float f14);

extern int part_l00_alloc_effect_slot_2(void *a0, float f12, float f13, float f14, float f15, float f16);

extern float math_random_angle(void);

extern void euler_rotation_basis(void *a0, void *a1);

/* The counter the level keeps for these objects. The sda attribute and this unit's -G8
   make the reference to it $gp-relative, the way retail has it. */
extern unsigned int g_effect_moby_count __attribute__((sda));

/* Creates the level's own object, fills the header the object carries, copies the two
   16-byte records it is given into it, and lets the shared helpers set the rest up.
   The object is returned; a null one is returned unchanged. */
void *effect_spawn_moby(Moby *owner, char *param, char *position, char *vector)
{
    Moby *newMoby;
    char *vars;
    char *posPtr;
    unsigned short flags;

    newMoby = (char *)CreateMoby(0x9A9 /* moby class 2473 */);
    if (newMoby != 0) {
        flags = newMoby->flags;
        newMoby->update_dist = 0xFF;
        newMoby->draw_dist = 0x1FF;
        newMoby->flags = flags | 0x100;

        vars = newMoby->pvars;
        posPtr = newMoby->position;
        *(int *)(vars + 0x44) = owner->oclass;
        *(int *)(vars + 0x34) = 0x78;
        *(float *)(vars + 0x4C) = 0.01f;
        *(int *)(vars + 0x40) = (int)param;

        *(Rac2TI128 *)posPtr = *(Rac2TI128 *)position;
        *(Rac2TI128 *)vars = *(Rac2TI128 *)vector;
        *(Rac2TI128 *)(vars + 0x20) = *(Rac2TI128 *)vector;

        *(int *)(vars + 0x50) = part_alloc_effect_slot(newMoby, 0, 1.0f, 1.0f, 1.0f);
        *(int *)(vars + 0x54) = 0;
        *(int *)(vars + 0x58) = 0;
        newMoby->state = 0;
        g_effect_moby_count = g_effect_moby_count + 1;
        *(int *)(vars + 0x5C) = part_l00_alloc_effect_slot_2(posPtr, 0.0f, 0.0f, 0.25f, 0.14f, 1.0f);
        newMoby->rot[0] = math_random_angle();
        newMoby->rot[1] = math_random_angle();
        newMoby->rot[2] = math_random_angle();
        newMoby->rot[3] = 0.0f;
        euler_rotation_basis(newMoby->rot_rows, newMoby->rot);
    }
    return newMoby;
}
