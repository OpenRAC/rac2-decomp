#include "structs/moby.h"

/* The emitter's own data. */
typedef struct {
    /* 0x00 */ f32 offset[4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 inv_duration; /* 1 / its duration */
    /* 0x28 */ s32 timer;
    u8 unk_2C[8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 ray_mask;
    u8 unk_3C[4];
    /* 0x40 */ s32 joint; /* of its parent (assumed) */
} EmitterVars;

extern Moby *func_003113F0(int oclass); /* CreateMoby */
extern void func_002EF818(void *matrix, void *angles); /* euler_to_matrix (assumed) */

/* Creates a particle emitter (moby class 2527) with its position, speed and fade time. Returns it, or 0. */
Moby *part_create_interpolated_emitter(Moby *parent, int joint, void *position, void *offset, void *velocity,
                                       int duration, int timer, int ray_mask)
{
    Moby *moby = func_003113F0(0x9DF /* moby class 2527 */);
    EmitterVars *vars;

    if (moby != 0) {
        moby->parent = parent;
        moby->update_dist = 0xFF;
        vars = moby->pvars;
        moby->draw_dist = 0xFF;
        func_002EF818(moby->rot_rows, moby->rot);
        qcopy(moby->position, position);
        qcopy(vars->offset, offset);
        qcopy(vars->velocity, velocity);
        vars->joint = joint;
        vars->timer = timer;
        vars->inv_duration = 1.0f / (float)duration;
        vars->ray_mask = ray_mask;
        vars->unk_34 = 0;
        vars->unk_20 = 0;
    }
    return moby;
}
