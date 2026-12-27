#include "names.h"
/* pickup_spawn_if_not_taken_pal, the PAL copy of pickup_spawn_if_not_taken: the same C, where 0.00029088825f
   becomes 0.0003490659f; moby_init_randomized_vars becomes moby_init_randomized_vars_pal. */
#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/spinning_collectible.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern u8 g_level_progress_flags[] MACRO_ADDR;
extern int g_current_map_index_word;
extern float g_collectible_spin_x __attribute__((sda));
extern float g_collectible_spin_y __attribute__((sda));
extern float g_collectible_spin_z __attribute__((sda));
extern Moby *g_pickup_first_moby __attribute__((sda));
extern Moby *g_moby_list_head_l05;
extern void moby_init_randomized_vars_pal(char *a0);

/* Creates a collectible of class 0x126C at a position, unless that one has already been collected (PAL). */
char *pickup_spawn_if_not_taken_pal(float *pos, u32 kind, s32 a2, s32 a3)
{
    Moby *moby;
    SpinningCollectibleVars *vars;
    Moby *listed;
    u8 *collected = g_level_progress_flags;

    if (kind >= 4 || collected[kind + (g_current_map_index_word << 2)] != 0)
        return 0;
    moby = CreateMoby(MOBY_CLASS_SPINNING_COLLECTIBLE);
    if (moby != 0) {
        float x, y, z, random_angle;

        vars = moby->pvars;
        moby->light = g_hero.moby->light;
        qcopy(moby->position, pos);
        moby->draw_dist = 0x40;
        moby->update_dist = 0x40;
        moby->in_view = 1;
        vars->flag_index = kind;
        qcopy(vars->base_position, moby->position);
        vars->base_position[3] = moby->rot[2];
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        random_angle = math_random_angle();
        x = g_collectible_spin_x;
        y = g_collectible_spin_y;
        z = g_collectible_spin_z;
        moby->rot[3] = random_angle;
        vars->unk_08 = a3;
        vars->unk_04 = a2;
        x *= PAL_SPEED(DEG_PER_SEC(1));
        y *= PAL_SPEED(DEG_PER_SEC(1));
        z *= PAL_SPEED(DEG_PER_SEC(1));
        vars->spin_z = z;
        vars->spin_x = x;
        vars->spin_y = y;
        moby->state = 1;
        moby_init_randomized_vars_pal(moby);
        set_moby_color(moby, 0x82, 0x82, 0x82);
        if (g_pickup_first_moby == 0) {
            for (listed = g_moby_list_head_l05; listed != 0; listed = listed->next) {
                if (listed->oclass == MOBY_CLASS_EQUIPMENT_HOLDER)
                    g_pickup_first_moby = listed;
            }
        }
    }
    return moby;
}
