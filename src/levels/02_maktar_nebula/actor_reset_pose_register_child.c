#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorResetVars {
    /* 0x00 */ u8 pad_00[0x370];
    /* 0x370 */ void *linked_mobys;
} MaktarActorResetVars;

/* Resets the actor pose, restores its child and registers both together. */
void actor_reset_pose_register_child(Moby *self, void *position) {
    VecQuad transform[4];
    MaktarActorResetVars *state = self->pvars;
    moby_set_state(self, 0x16, 4);
    anim_start_immediate((s8 *)self, 0, 0);
    moby_transform_joint_point(self, 0, transform);
    copy_matrix3x4((state->linked_mobys) + 0xC0, transform);
    *(VecQuad *)((Moby *)state->linked_mobys)->position = transform[3];
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = self->pclass->collision;
    ((Moby *)state->linked_mobys)->flags &= 0xFFBE;
    ((Moby *)state->linked_mobys)->flags |= 0x1000;
    ((Moby *)state->linked_mobys)->collision = *(int *)(*(char **)((state->linked_mobys) + 0x24) + 0x10);
    self->death_count = 0;
    moby_fuse_linked_objects(self, position, self->rot, &state->linked_mobys, 1);
}
