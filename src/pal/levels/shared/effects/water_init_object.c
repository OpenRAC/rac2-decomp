#include "common.h"
#include "units.h"
#include "pal_units.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "structs/moby.h"
#include "structs/water_pool.h"
#include "vector_math.h"

/* water_init_object in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */

extern void water_start_ripple_patch(PoolTile *tiles, s32 count, f32 x, f32 y, f32 radius, f32 strength);

/* Sets up the water object, builds its ripple patches and drops a few random ripples (PAL). */
void water_init_object_pal(WaterBody *water) {
    WaterControl *control = water->moby->pvars;
    f32 rippleX;
    f32 rippleY;
    s32 i;
    s32 j;

    water->moby->command = 0;
    water->moby->flags |= 1;
    water->moby->pclass->type = MOBY_TYPE_WATER;
    control->shots_to_freeze = 0x19;
    control->wave_angle = control->wave_angle * DEG(1);
    control->wave_speed = control->wave_speed * PAL_SPEED(PER_SEC(DEG(1)));
    water_register_model_header(water->moby, water->model_count,
                      water->model_words_used, water->models,
                      water->model_words);
    water_select_table_slot(water->moby, water->models,
                      water->model_words);
    if (control->first_tile == 0) {
        water->moby->update_dist = 0xFF;
        water_clear_ripple_grids(water->tiles, water->tile_total);
        water_normalize_table(1.0f);
        level_setup_lighting(water->tiles, water->tile_places,
                          water->tile_total);
        water_process_patches(water->tiles, water->tile_places,
                          water->tile_total);
        water_link_neighbor_patches(water->tiles, water->tile_total);
        water_copy_halfword_to_patches(water->tiles, water->tile_blocks,
                          water->tile_total);
        if (control->is_frozen == 0) {
            for (i = 0; i < water->tile_total; i++) {
                for (j = 0; j < 2; j++) {
                    rippleX = water->tiles[i].x +
                        math_random_float_range(-6.0f, 6.0f);
                    rippleY = water->tiles[i].y +
                        math_random_float_range(-6.0f, 6.0f);
                    water_start_ripple_patch(water->tiles, water->tile_total,
                                      rippleX, rippleY, 2.0f, 0.2f);
                }
            }
        }
    }
    water->moby->draw_dist = 0;
    water->moby->state = 1;
}
