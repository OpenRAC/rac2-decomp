#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/falling_breakable.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_falling_breakable_rate __attribute__((sda));
extern CollisionHit g_collision_hit_l17 NOT_SDA;
extern unsigned char g_breakable_model_index[];
extern char *g_moby_classes_l17[];

/* Falling breakable (PAL): drops to the ground while idle, and after it is hit it swaps to its broken model, plays the break animation, and removes itself when the timer runs out. */
void falling_breakable_update_pal(Moby *self) {
    union { VecQuad q; float f[4]; } oldpos, delta;
    FallingBreakableVars *vars = self->pvars;
    float ground;
    unsigned char model_index;
    oldpos.q = *(VecQuad *)self->position;
    switch (self->state) {
    case 0:
        if (vars->respawn_group != -1) {
            ground = coll_probe_ground_height_below(self->position, 0, 0.5f);
            vars->hit_moby = g_collision_hit_l17.moby;
            if (ground < self->position[2]) {
                vars->fall_speed += g_falling_breakable_rate * PAL_ACCEL(PER_SEC_SQ(1));
                self->position[2] -= vars->fall_speed;
            } else {
                vars->fall_speed = 0;
                self->position[2] = ground;
            }
        }
        break;
    case 1:
        if (self->seq == 1 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            self->oclass = 0x921;
            model_index = g_breakable_model_index[0];
            self->class_slot = model_index;
            self->pclass = g_moby_classes_l17[self->class_slot];
            self->collision = self->pclass->collision;
            anim_start_immediate(self, 0, 0);
            self->state = 2;
            if (vars->respawn_group != -1) vars->respawn_delay = 500;
        }
        break;
    case 2:
        if (vars->respawn_group != -1 && fast_dec_word_timer(&vars->respawn_delay)) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    FastVecSub(&delta, self->position, &oldpos);
    moby_ride_from_poses(&vars->ride, &delta, self->rot, self->rot);
}
