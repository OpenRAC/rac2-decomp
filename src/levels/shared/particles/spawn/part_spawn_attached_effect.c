/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/moby.h"

typedef int Quad __attribute__((mode(TI)));

/* The start of the class data that Moby.pclass points to. */
typedef struct {
    u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
} MobyClass;

/* Moby.pvars of the class that is spawned here. */
typedef struct {
    /* 0x00 */ f32 position[4]; /* where it started */
    /* 0x10 */ Moby *owner;
    /* 0x14 */ s32 timer;
} AttachedEffectVars;

#define ATTACHED_EFFECT_CLASS 2456

extern void func_002A0F48(Moby *moby);
extern float g_attached_effect_scale __attribute__((sda));

/* Spawns the effect moby of an owner at a position. It returns the moby, or 0 when there is no room. */
Moby *part_spawn_attached_effect(Moby *owner, Quad *position)
{
    Moby *moby = CreateMoby(ATTACHED_EFFECT_CLASS);

    if (moby != 0) {
        AttachedEffectVars *vars;

        moby->in_view = 1;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        moby->scale = ((MobyClass *)moby->pclass)->scale * g_attached_effect_scale;
        vars = moby->pvars;
        vars->owner = owner;
        qcopy(vars->position, position);
        qcopy(moby->position, position);
        vars->timer = 0;
        func_002A0F48(moby);
    }
    return moby;
}
