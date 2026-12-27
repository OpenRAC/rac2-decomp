#include "common.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/gameplay.h"

#include "moby_classes.h"
#include "pvars/water.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    int kind;
    int count;
    void *table0;
    void *table1;
    void *small0;
    void *counts;
    void *table2;
    void *table3;
    void *small1;
    void *small2;
    void *owner;
    void *callback;
    void *callback2;
} L08SpawnBlock;
extern char g_water_spawn_table_zero[];
extern char g_water_spawn_table_one[];
extern char g_water_spawn_table_two[];
extern char g_water_spawn_table_three[];
extern int g_water_spawn_counts[2] __attribute__((sda));
extern u16 g_water_small_spawn_table[] SDATA(D_L08_001B01C8);
extern int g_water_small_spawn_value_a __attribute__((sda));
extern int g_water_small_spawn_value_b __attribute__((sda));
extern void water_start_effect(void);
extern void water_init_object_pal(L08SpawnBlock *);
extern void water_update_controller_pal(L08SpawnBlock *);

/* Runs the shared spawn routines for the object, unless the level's player (the entity at
   g_hero.ship_moby, kind 0x45) is alive while the mode word at +0x2294 is 0x31. The count
   is the state's +0x10 plus an entry of g_water_spawn_counts picked by +0x18 (1 when -1); state
   0 sets the object up first and then shares state 1's step, state 2 has its own. */
void water_update_pal(Moby *object)
{
    L08SpawnBlock spawn_block;
    Moby *hero = g_hero.ship_moby;
    WaterVars *vars;
    int spawn_count;

    if (hero != 0 && hero->oclass == MOBY_CLASS_FIGHTER_JET &&
        hero->state != MOBY_FREE && hero->state != MOBY_DELETED &&
        g_hero.state.current == HERO_STATE_RIDE)
        return;
    vars = object->pvars;
    if (vars == 0)
        return;
    spawn_count = 1;
    if (vars->tile_group != -1)
        spawn_count = g_water_spawn_counts[vars->tile_group];
    spawn_count += vars->first_tile;
    spawn_block.kind = 7;
    spawn_block.count = spawn_count;
    spawn_block.small1 = &g_water_small_spawn_value_a;
    spawn_block.small2 = &g_water_small_spawn_value_b;
    spawn_block.table0 = g_water_spawn_table_zero;
    spawn_block.table1 = g_water_spawn_table_one;
    spawn_block.small0 = g_water_small_spawn_table;
    spawn_block.counts = g_water_spawn_counts;
    spawn_block.table2 = g_water_spawn_table_two;
    spawn_block.table3 = g_water_spawn_table_three;
    spawn_block.owner = object;
    spawn_block.callback = water_start_effect;
    spawn_block.callback2 = gfx_add_draw_callback_first;
    switch (object->state) {
    case 0:
        water_init_object_pal(&spawn_block);
        water_add_splash_entry(object, vars->splash_height);
    case 1:
        water_update_controller_pal(&spawn_block);
        break;
    case 2:
        water_advance_controller_state(&spawn_block);
        break;
    }
    water_update_ripple_patches(&spawn_block);
}
