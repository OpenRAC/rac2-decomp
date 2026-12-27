#include "common.h"
#include "structs/water_pool.h"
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
void grouped_object_update_by_state(Moby *moby)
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
            WaterBody water;
            slotCount += vars->first_tile;
            water.tile_total = 10;
            water.tile_end = slotCount;
            water.model_count = &g_grouped_object_out_value_a;
            water.model_words_used = &g_grouped_object_out_value_b;
            water.tiles = g_water_grid_data_l04;
            water.tile_places = g_grouped_object_call_arg_b;
            water.tile_blocks = g_grouped_object_short_table;
            water.tile_counts = g_grouped_object_slot_counts;
            water.model_words = g_grouped_object_call_arg_c;
            water.models = g_grouped_object_call_arg_d;
            water.draw = group_run_shared_routine;
            water.add_draw_callback = gfx_add_draw_callback_third;
            water.moby = moby;
            switch ((unsigned char)(s8)moby->state) {
            case 0:
                water_init_object(&water);
                water_add_splash_entry(moby, vars->splash_height);
                /* Fall through. */
            case 1:
                water_update_controller(&water);
                break;
            case 2:
                water_advance_controller_state(&water);
                break;
            }
            water_update_ripple_patches(&water);
        }
    }
}
