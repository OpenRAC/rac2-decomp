#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
#include "pvars/gold_bolt.h"

extern u32 g_pHeroMoby[];
extern f32 g_spin_rate_x __attribute__((sda));
extern f32 g_spin_rate_y __attribute__((sda));
extern f32 g_spin_rate_z __attribute__((sda));
extern void gold_bolt_glow_init_pal(void *a0);

/* Spawns a gold bolt moby at a position, already in its idle state, with random spin angles.
 * Adapted from the state 0 of RAC1's gold_bolt_update (GPL-3.0). */
void *SpawnGoldBolt_pal(void *position, void *owner_a, void *owner_b, void *owner_c) {
    Moby *bolt;
    GoldBoltVars *vars;
    f32 value, spin_x, spin_y, spin_z;

    bolt = (u8 *)CreateMoby(MOBY_CLASS_GOLD_BOLT);
    if (bolt != 0) {
        vars = bolt->pvars;
        bolt->light = *(u64 *)((u8 *)g_pHeroMoby[0] + 0x38);
        qcopy(bolt->position, position);
        bolt->draw_dist = 0x5A;
        bolt->update_dist = 0x40;
        bolt->in_view = 1;
        vars->first_owner = (u32)owner_a;
        qcopy(vars->start, bolt->position);
        value = bolt->rot[2];
        vars->start[3] = value;
        value = math_random_angle();
        bolt->rot[0] = value;
        value = math_random_angle();
        bolt->rot[1] = value;
        value = math_random_angle();
        bolt->rot[2] = value;
        value = math_random_angle();
        spin_x = g_spin_rate_x;
        spin_y = g_spin_rate_y;
        spin_z = g_spin_rate_z;
        bolt->rot[3] = value;
        vars->third_owner = (u32)owner_c;
        vars->second_owner = (u32)owner_b;
        vars->spin[2] = spin_x * PAL_SPEED(0.00029088825f);
        vars->spin[1] = spin_y * PAL_SPEED(0.00029088825f);
        vars->spin[0] = spin_z * PAL_SPEED(0.00029088825f);
        bolt->state = 1;
        gold_bolt_glow_init_pal(bolt);
    }
    return (s32)bolt;
}
