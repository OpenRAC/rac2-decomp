#include "common.h"
#include "structs/moby.h"

/* Aim-helper step: the shared func_002AB8C0 tail takes self + 0x50 on both paths. */
typedef int TI128 __attribute__((mode(TI)));

extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, void *);
extern void vec_resolve_direction(char *, char *, char *, char *);
extern void moby_init_launched_object(char *, char *, int, int, int, float);
extern void anim_start_blended(char *, int, int, int);
extern void SetDeathBits(char *, int, int);
extern void gfx_start_color_fade(char *, char *);
extern void gfx_update_color_fade(char *, char *);

/* One step of an object that can be hit: it takes damage from what touches it, and when its health
   runs out it switches to its defeated state and plays that animation. */
void destructible_update(Moby *self, char *state)
{
    char *vars = state;
    char *attacker;
    struct { TI128 in; float out[4]; } aim;
    float health;
    float hitAmount;

    if (self->state == 4)
        return;
    attacker = moby_get_hit(self, 0xC30000, 0);
    hitAmount = moby_update_aim_target_strength(self, attacker);
    if (0.0f < hitAmount) {
        health = *(float *)(vars + 0x20) - *(float *)(attacker + 0x2C);
        *(float *)(vars + 0x20) = health;
        if (0.0f < health) {
            *(float *)(vars + 0x78) = 0.13333334028720856f;
            *(float *)(vars + 0x7C) = 0.11666667461395264f;
            aim.in = *(TI128 *)(attacker + 0x10);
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
            aim.in = *(TI128 *)(attacker + 0x10);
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

