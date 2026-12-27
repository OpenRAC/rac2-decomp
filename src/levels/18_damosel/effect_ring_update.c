#include "common.h"
#include "structs/water_pool.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "pvars/damosel_effect_ring.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/gameplay.h"

extern CameraSystem g_camera_l18;
extern int g_ring_effect_count_table __attribute__((sda));
extern int g_ring_effect_arg_a __attribute__((sda));
extern int g_ring_effect_arg_b __attribute__((sda));
extern int g_ring_effect_arg_c __attribute__((sda));
extern char g_water_grid_data_l18[], g_effect_ring_data_a[], g_effect_ring_data_b[], g_effect_ring_data_c[];
extern void part_effect_callback(void);
/* Updates a ring of linked effects (moby class 3929) by calling the shared effect code for the current state. It does nothing while the hero is in a special mode. */
void effect_ring_update(Moby *moby) {
    DamoselEffectRingVars *vars;
    Moby *hero = g_hero.ship_moby;
    WaterBody water;
    int count;
    if (hero && hero->oclass == MOBY_CLASS_FIGHTER_JET && hero->state != MOBY_FREE && hero->state != MOBY_DELETED && g_hero.state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (!vars) return;
    if (vars->first_tile && moby->state && vars->region != -1 && !coll_point_inside_region(g_camera_l18.pos, vars->region)) return;
    count = 1;
    if (vars->tile_group != -1) count = (&g_ring_effect_count_table)[vars->tile_group];
    count += vars->first_tile;
    water.tile_total=0x12;
    water.tile_end=count;
    water.model_count=&g_ring_effect_arg_b;
    water.model_words_used=&g_ring_effect_arg_c;
    water.tiles=g_water_grid_data_l18;
    water.tile_places=g_effect_ring_data_a;
    water.tile_blocks=&g_ring_effect_arg_a;
    water.tile_counts=&g_ring_effect_count_table;
    water.model_words=g_effect_ring_data_b;
    water.models=g_effect_ring_data_c;
    water.moby=moby;
    water.draw=part_effect_callback;
    water.add_draw_callback=gfx_add_draw_callback_third;
    switch(moby->state) {
    case 0: water_init_object(&water); water_add_splash_entry(moby, vars->splash_height);
    case 1: water_update_controller(&water); break;
    case 2: water_advance_controller_state(&water); break;
    }
    water_update_ripple_patches(&water);
}
