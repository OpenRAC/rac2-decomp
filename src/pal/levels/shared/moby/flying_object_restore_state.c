#include "common.h"
#include "pvars/flying_enemy3987.h"
#include "structs/moby.h"

extern char *moby_get_motion_data(u8 *);
extern void moby_init_spawned_sub_object_pal(char *, int);
extern void follower_start_random_push_pal(unsigned char *);

/* Restores the flying object's state and its linked motion record. */
void flying_object_restore_state_pal(Moby *self) {
    FlyingEnemy3987Vars *state = self->pvars;
    char *motion = (char *)moby_get_motion_data(self);
    *(s32 *)(motion + 0x148) = 10;
    moby_init_spawned_sub_object_pal((char *)self, 1);
    state->info.health = 10.0f;
    self->state = 1;
    self->update_dist = 255;
    self->draw_dist = 511;
    self->flags |= MOBY_OWN_MATRIX;
    self->scale = 0.07999999821186066f;
    state->unk_268 = 0;
    state->handle = -1;
    follower_start_random_push_pal(self);
}

