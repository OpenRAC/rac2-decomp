#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingObject2Vars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0xE4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} FlyingObject2Vars;

extern char *moby_get_motion_data(u8 *);
extern void moby_init_spawned_sub_object_pal(char *, int);
extern void follower_start_random_push_pal(unsigned char *);

/* Restores the flying object's state and its linked motion record. */
void flying_object_restore_state_pal(Moby *self) {
    FlyingObject2Vars *state = self->pvars;
    char *motion = (char *)moby_get_motion_data(self);
    *(s32 *)(motion + 0x148) = 10;
    moby_init_spawned_sub_object_pal((char *)self, 1);
    state->unk_180 = 10.0f;
    self->state = 1;
    self->update_dist = 255;
    self->draw_dist = 511;
    self->flags |= MOBY_OWN_MATRIX;
    self->scale = 0.07999999821186066f;
    state->unk_268 = 0;
    state->unk_26C = -1;
    follower_start_random_push_pal(self);
}

