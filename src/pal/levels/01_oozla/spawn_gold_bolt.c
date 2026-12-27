#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
extern u32 g_pHeroMoby[];
extern f32 g_spin_rate_x __attribute__((sda));
extern f32 g_spin_rate_y __attribute__((sda));
extern f32 g_spin_rate_z __attribute__((sda));
extern void gold_bolt_glow_init_pal(void *a0);

/* Spawns a gold bolt moby at a position, already in its idle state, with random spin angles.
 * Adapted from the state 0 of RAC1's gold_bolt_update (GPL-3.0). */
void *SpawnGoldBolt_pal(void *position, void *owner_a, void *owner_b, void *owner_c) {
    Moby *moby;
    GoldBolt4688Vars *vars;
    f32 value, spin_x, spin_y, spin_z;

    moby = (u8 *)CreateMoby(MOBY_CLASS_GOLD_BOLT);
    if (moby != 0) {
        vars = moby->pvars;
        moby->light = *(u64 *)((u8 *)g_pHeroMoby[0] + 0x38);
        qcopy(moby->position, position);
        moby->draw_dist = 0x5A;
        moby->update_dist = 0x40;
        moby->in_view = 1;
        vars->owner_a = (u32)owner_a;
        qcopy(vars->home, moby->position);
        value = moby->rot[2];
        vars->home[3] = value;
        value = math_random_angle();
        moby->rot[0] = value;
        value = math_random_angle();
        moby->rot[1] = value;
        value = math_random_angle();
        moby->rot[2] = value;
        value = math_random_angle();
        spin_x = g_spin_rate_x;
        spin_y = g_spin_rate_y;
        spin_z = g_spin_rate_z;
        moby->rot[3] = value;
        vars->owner_c = (u32)owner_c;
        vars->owner_b = (u32)owner_b;
        vars->unk_68 = spin_x * PAL_SPEED(0.00029088825f);
        vars->unk_64 = spin_y * PAL_SPEED(0.00029088825f);
        vars->unk_60 = spin_z * PAL_SPEED(0.00029088825f);
        moby->state = 1;
        gold_bolt_glow_init_pal(moby);
    }
    return (s32)moby;
}
