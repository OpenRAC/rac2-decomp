#include "common.h"
#include "structs/moby.h"

/* func_L02_003D47B0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

typedef int TI128 __attribute__((mode(TI)));

extern float math_random_float_range(float, float);

extern void moby_set_state(char *, int, int);

extern void set_moby_color(char *, int, int, int);

extern void chainblade_pick_idle_anim(char *, int);

extern void chainblade_spawn_chain_links(char *);

extern float fast_arc_tan(float, float);

typedef struct {
    char pad0[0x80];
    float x;
    float y;
} Hero;

extern Hero g_hero_state;

extern int g_chainblade_start_waypoint __attribute__((sda));

/* Puts the Chainblade back at its start spot facing the hero and resets its timers and phase. */
void chainblade_reset_to_start(Moby *self, int hitCooldown) {
    char *state = self->pvars;
    float randomAngle;
    Hero *hero;

    *(float *)(state + 0x20) = (float)*(short *)(state + 0x24);
    randomAngle = math_random_float_range(0.0f, 1.5707965f);
    *(float *)(state + 0x304) = 0.0f;
    *(short *)(state + 0x32C) = 0;
    *(int *)(state + 0x300) = 0;
    *(short *)(state + 0x32A) = 0;
    *(short *)(state + 0x98) = 0;
    *(float *)(state + 0x2F4) = randomAngle;
    moby_set_state(self, 2, 1);
    chainblade_pick_idle_anim(self, 1);
    *(unsigned char *)(state + 0x7A) = 0;
    *(unsigned char *)(state + 0x2E) = 1;
    self->in_view = 1;
    self->flags = self->flags & 0xFFFE;
    self->collision = *(int *)(self->pclass + 0x10);
    self->flags = (self->flags | 0x1000) & 0xFFFD;
    self->unk_7F = 0;
    /* The destination is named so that its address is formed first, as in retail: written
       inline, the source's small-data address goes into a register while the right-hand side
       is expanded, before the destination's, and the two address registers swap. */
    {
        TI128 *dst = (TI128 *)self->position;

        *dst = *(TI128 *)&g_chainblade_start_waypoint;
    }
    hero = &g_hero_state;
    self->rot[2] = fast_arc_tan(hero->x - self->position[0],
                                            hero->y - self->position[1]);
    *(int *)(state + 0x310) = 0;
    *(short *)(state + 0x318) = 0;
    *(short *)(state + 0x31A) = 0;
    chainblade_spawn_chain_links(self);
    if (*(short *)(state + 0x60) != 0) {
        *(short *)(state + 0x60) = 0;
        set_moby_color(self, *(unsigned char *)(state + 0x64),
                      *(unsigned char *)(state + 0x65),
                      *(unsigned char *)(state + 0x66));
        *(short *)(state + 0x62) = 1;
    }
    *(short *)(state + 0x330) = hitCooldown;
}
