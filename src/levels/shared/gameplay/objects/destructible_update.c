#include "common.h"
#include "units.h"
#include "pvars/spawner3098.h"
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
    Spawner3098Vars *vars = state;
    Impact *attacker;
    struct { VecQuad in; float out[4]; } aim;
    float health;
    float hitAmount;

    if (self->state == 4)
        return;
    attacker = moby_get_hit(self, 0xC30000, 0);
    hitAmount = moby_update_aim_target_strength(self, attacker);
    if (0.0f < hitAmount) {
        health = vars->info.health - attacker->damage;
        vars->info.health = health;
        if (0.0f < health) {
            vars->knock.speed = PER_SEC(8);
            vars->knock.rise_speed = PER_SEC(7);
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)aim.out, (u8 *)vars + 0x78, (u8 *)vars + 0x7C);
            moby_init_launched_object(self, (u8 *)vars + 0x60, 3, 1, 0, aim.out[0]);
            if (1.0f <= hitAmount) {
                vars->unk_057 = 0x78;
                self->state = 3;
                anim_start_blended(self, 2, 0, 0);
            } else {
                vars->unk_057 = 0x78;
            }
        } else {
            self->flags &= ~MOBY_IS_TARGET;
            vars->unk_057 = 0xFA;
            self->state = 4;
            vars->knock.speed = PER_SEC(11);
            vars->knock.rise_speed = PER_SEC(7);
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)(aim.out + 1), (u8 *)vars + 0x78, (u8 *)vars + 0x7C);
            moby_init_launched_object(self, (u8 *)vars + 0x60, 3, 1, 0, aim.out[1]);
            vars->knock.top_anim_time = 5.0f;
            vars->knock.land_anim_time = 10.0f;
            if (self->next_seq != 3)
                anim_start_blended(self, 3, 0, 0);
            SetDeathBits(self, 0, 3);
        }
        gfx_start_color_fade(self, (u8 *)vars + 0x50);
    }
    self->hit_slot = MOBY_NO_HIT;
    gfx_update_color_fade(self, (u8 *)vars + 0x50);
}
