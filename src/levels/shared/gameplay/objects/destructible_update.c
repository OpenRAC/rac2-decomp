#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/animation.h"

/* Aim-helper step: the shared gfx_update_color_fade tail takes self + 0x50 on both paths. */

extern void vec_resolve_direction(char *, char *, char *, char *);
extern void moby_init_launched_object(char *, char *, int, int, int, float);

/* One step of an object that can be hit: it takes damage from what touches it, and when its health
   runs out it switches to its defeated state and plays that animation. */
void destructible_update(Moby *self, char *state)
{
    char *vars = state;
    Impact *attacker;
    struct { VecQuad in; float out[4]; } aim;
    float health;
    float hitAmount;

    if (self->state == 4)
        return;
    attacker = moby_get_hit(self, 0xC30000, 0);
    hitAmount = moby_update_aim_target_strength(self, attacker);
    if (0.0f < hitAmount) {
        health = *(float *)(vars + 0x20) - attacker->damage;
        *(float *)(vars + 0x20) = health;
        if (0.0f < health) {
            *(float *)(vars + 0x78) = 0.13333334028720856f;
            *(float *)(vars + 0x7C) = 0.11666667461395264f;
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)aim.out, vars + 0x78, vars + 0x7C);
            moby_init_launched_object(self, vars + 0x60, 3, 1, 0, aim.out[0]);
            if (1.0f <= hitAmount) {
                *(u8 *)(vars + 0x57) = 0x78;
                self->state = 3;
                anim_start_blended(self, 2, 0, 0);
            } else {
                *(u8 *)(vars + 0x57) = 0x78;
            }
        } else {
            self->flags &= ~MOBY_IS_TARGET;
            *(u8 *)(vars + 0x57) = 0xFA;
            self->state = 4;
            *(float *)(vars + 0x78) = 0.18333333730697632f;
            *(float *)(vars + 0x7C) = 0.11666667461395264f;
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)(aim.out + 1), vars + 0x78, vars + 0x7C);
            moby_init_launched_object(self, vars + 0x60, 3, 1, 0, aim.out[1]);
            *(float *)(vars + 0xB0) = 5.0f;
            *(float *)(vars + 0xB4) = 10.0f;
            if (self->next_seq != 3)
                anim_start_blended(self, 3, 0, 0);
            SetDeathBits(self, 0, 3);
        }
        gfx_start_color_fade(self, vars + 0x50);
    }
    self->hit_slot = MOBY_NO_HIT;
    gfx_update_color_fade(self, vars + 0x50);
}
