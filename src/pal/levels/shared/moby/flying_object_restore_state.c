#include "common.h"
#include "pvars/flying_enemy3987.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

extern void moby_init_spawned_sub_object_pal(char *, int);
extern void follower_start_random_push_pal(unsigned char *);

/* Restores the flying object's state and its linked motion record. */
void flying_object_restore_state_pal(Moby *self) {
    FlyingEnemy3987Vars *state = self->pvars;
    FlightMotion *motion = moby_get_motion_data(self);
    motion->max_health = 10;
    moby_init_spawned_sub_object_pal((char *)self, 1);
    state->info.health = 10.0f;
    self->state = 1;
    self->update_dist = 255;
    self->draw_dist = 511;
    self->flags |= MOBY_OWN_MATRIX;
    self->scale = 0.07999999821186066f;
    state->delay = 0;
    state->handle = -1;
    follower_start_random_push_pal(self);
}
