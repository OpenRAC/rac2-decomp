#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void euler_rotation_basis(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 parent;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 target;
    /* 0x28 */ f32 unk_28;
} MobySpawnLinkedVars;

/* Creates a linked object that follows a parent and a target. It returns 1 if the object
   was made. */
int moby_spawn_linked(char *parent_arg, char *target_arg, float value_a, float value_b)
{
    Moby *parent = parent_arg;
    char *target = target_arg;
    Moby *child = CreateMoby(MOBY_CLASS_PART_GROW_FADE_GLOW);
    MobySpawnLinkedVars *child_vars;

    if (child != 0) {
        child->parent = parent;
        child->update_dist = 0xFF;
        vec_copy(child->position, parent->position);
        vec_copy(child->rot, parent->rot);
        euler_rotation_basis(child->rot_rows);
        child_vars = child->pvars;
        child_vars->parent = (int)parent;
        child_vars->target = (int)target;
        child_vars->unk_20 = value_a;
        child_vars->unk_28 = value_b;
        return 1;
    }
    return 0;
}
