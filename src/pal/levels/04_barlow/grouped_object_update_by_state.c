#include "common.h"
#include "moby_classes.h"
#include "pvars/grouped_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/hero.h"

/* Eight group counts and ten signed slot indices, addressed through $gp. */
extern int g_grouped_object_slot_counts[8] __attribute__((sda));
extern short g_grouped_object_short_table[10] __attribute__((sda));
extern int g_grouped_object_out_value_a __attribute__((sda));
extern int g_grouped_object_out_value_b __attribute__((sda));
extern char g_water_grid_data_l04[], g_grouped_object_call_arg_b[], g_grouped_object_call_arg_c[], g_grouped_object_call_arg_d[];
extern void group_run_shared_routine(void);

/* Runs the shared per-frame code for an object that belongs to a group, calling a different routine for each of its states. */
void grouped_object_update_by_state_pal(Moby *moby)
{
    GroupedObjectVars *vars;
    Moby *player = g_hero.ship_moby;
    if (player && player->oclass == MOBY_CLASS_FIGHTER_JET &&
        (unsigned char)(char)player->state != MOBY_FREE && (unsigned char)(char)player->state != MOBY_DELETED &&
        g_hero.state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (vars) {
        int groupIndex = vars->tile_group;
        int slotCount = 1;
        if (groupIndex != -1) slotCount = g_grouped_object_slot_counts[groupIndex];
        {
            int callArgs[13];
            slotCount += vars->first_tile;
            callArgs[0] = 10;
            callArgs[1] = slotCount;
            callArgs[8] = (int)&g_grouped_object_out_value_a;
            callArgs[9] = (int)&g_grouped_object_out_value_b;
            callArgs[2] = (int)g_water_grid_data_l04;
            callArgs[3] = (int)g_grouped_object_call_arg_b;
            callArgs[4] = (int)g_grouped_object_short_table;
            callArgs[5] = (int)g_grouped_object_slot_counts;
            callArgs[6] = (int)g_grouped_object_call_arg_c;
            callArgs[7] = (int)g_grouped_object_call_arg_d;
            callArgs[11] = (int)group_run_shared_routine;
            callArgs[12] = (int)gfx_add_draw_callback_third;
            callArgs[10] = (int)moby;
            switch ((unsigned char)(s8)moby->state) {
            case 0:
                water_init_object_pal(callArgs);
                water_add_splash_entry(moby, vars->splash_height);
                /* Fall through. */
            case 1:
                water_update_controller_pal(callArgs);
                break;
            case 2:
                water_advance_controller_state(callArgs);
                break;
            }
            water_update_ripple_patches(callArgs);
        }
    }
}
