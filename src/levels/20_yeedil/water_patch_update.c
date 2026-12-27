#include "common.h"
#include "structs/water_pool.h"
#include "moby_classes.h"
#include "pvars/water_patch.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/water_header_slots.h"

/* Counts and masks have unknown owning extents; these GP address views do not
 * give them invented small array bounds. The initializer consumes six masks. */
extern int g_water_patch_slot_counts[] SDATA(D_L20_001B2330);
extern u16 g_water_patch_masks[] SDATA(D_L20_001B2338);
extern int g_water_patch_slot_count __attribute__((sda));
extern int g_water_patch_used __attribute__((sda));
extern Moby *g_moby_pool_start_l20 __attribute__((sda));
extern u8 g_water_tile_grid[];
extern u8 g_water_patch_parameters[];
extern int g_water_patch_buffer[];
extern WaterHeaderSlots g_water_header_slots[];
extern void level_start_fixed_effect(void);


/* Runs a patch of water (moby class 4685). It builds and draws the water tiles and turns on the objects linked to it. */
void water_patch_update(Moby *object)
{
    WaterBody water;
    WaterPatchVars *state;
    Moby *controller = g_hero.ship_moby;
    int count;
    int remaining;
    int *child;
    int absent;

    if (controller != 0 && controller->oclass == MOBY_CLASS_FIGHTER_JET &&
        controller->state != MOBY_FREE && controller->state != MOBY_DELETED &&
        g_hero.state.current == HERO_STATE_RIDE)
        return;
    state = object->pvars;
    if (state == 0)
        return;
    count = 1;
    if (state->tile_group != -1)
        count = g_water_patch_slot_counts[state->tile_group];
    count += state->first_tile;
    water.tile_total = 6;
    water.tile_end = count;
    water.model_count = &g_water_patch_slot_count;
    water.model_words_used = &g_water_patch_used;
    water.tiles = g_water_tile_grid;
    water.tile_places = g_water_patch_parameters;
    water.tile_blocks = g_water_patch_masks;
    water.tile_counts = g_water_patch_slot_counts;
    water.model_words = g_water_patch_buffer;
    water.models = g_water_header_slots;
    water.moby = object;
    water.draw = level_start_fixed_effect;
    water.add_draw_callback = gfx_add_draw_callback_third;
    switch (object->state) {
    case 0:
        water_init_object(&water);
        water_add_splash_entry((u32)object, state->splash_height);
    case 1:
        water_update_controller(&water);
        break;
    case 2:
        absent = -1;
        water_advance_controller_state(&water);
        child = (int *)state->children;
        for (remaining = 3; remaining >= 0; --remaining, ++child) {
            if (*child != absent)
                moby_set_flag_bit(&g_moby_pool_start_l20[*child], state->is_frozen);
        }
        break;
    }
    water_update_ripple_patches(&water);
}
