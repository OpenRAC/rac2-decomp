#include "common.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"

typedef struct { u8 pad[0x100]; } Ent;

extern int func_2F9A90();
extern s32 func_327898(s32, s32);
extern void func_329EC0(Ent *, f32);

/* Counts down the creature's timers and ages it by one frame. */
void sandfly_tick_timers(char *moby) {
    Moby *self = moby;
    SandflyVars *vars = self->pvars;

    if (self->command != 0) {
        self->command = 0;
        if (vars->life < 0xC8) {
            vars->life = (s16)func_327898(0x12C, 0x168);
        }
    }
    if (vars->attack_kind == 2) {
        func_2F9A90(&vars->life);
    }
    if (self->state_time < 0x7FFD) {
        self->state_time += 1;
    }
    func_2F9A90(&vars->timer);
    func_2F9A90(&vars->attack_delay);
    if (self->state >= 2) {
        func_329EC0((Ent *)self, vars->lowest_z);
    }
}

