#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/gameplay.h"

#include "pvars/damosel_effect_ring.h"
#include "structs/moby.h"
#include "structs/particles/circling_effect.h"

typedef struct {
    u8 pad00[8];
    char *kinds[2];
} PartRandomBurstVars;
extern f32 g_random_burst_pitch_deg __attribute__((sda));
extern f32 g_random_burst_pitch_spread __attribute__((sda));
extern f32 g_random_burst_x_base __attribute__((sda));
extern f32 g_random_burst_x_spread __attribute__((sda));
extern f32 g_random_burst_y_base __attribute__((sda));
extern f32 g_random_burst_y_spread __attribute__((sda));
extern s32 g_random_burst_count __attribute__((sda));
extern s32 g_orbit_effect_life_min __attribute__((sda));
extern s32 g_orbit_effect_life_max __attribute__((sda));
extern f32 g_random_burst_size_table[2] __attribute__((sda));
extern f32 g_orbit_effect_radius_table[2] __attribute__((sda));
extern f32 g_random_burst_size_spread_table[2] __attribute__((sda));
extern char *g_orbit_effect_name_table[2] __attribute__((sda));
extern char g_burst_origin_position[] __attribute__((sda));
extern char *part_create_orbiting_effect(char *p0, float f0, float f1, float f2, float f3, float f4, s16 p1, char *p2, s32 p3, char *p4);

/* Throws out a random burst of orbiting effects from a fixed spot, each with a random direction, size and lifetime. (PAL version) */
void part_spawn_random_burst_l18_pal(Moby *self) {
    PartRandomBurstVars *vars = self->pvars;
    s32 i;
    s32 look;
    f32 radius;
    f32 angle;
    f32 z;
    f32 size;

    for (i = 0; i < g_random_burst_count; i++) {
        look = math_random_int_below(2);
        radius = g_random_burst_x_base + math_random_float_range(-g_random_burst_x_spread, g_random_burst_x_spread);
        angle = g_random_burst_y_base + math_random_float_range(-g_random_burst_y_spread, g_random_burst_y_spread);
        z = -((g_random_burst_pitch_deg + math_random_float_range(-g_random_burst_pitch_spread, g_random_burst_pitch_spread)) * PAL_SPEED(0.00029088825f));
        size = g_random_burst_size_table[look] + math_random_float_range(-g_random_burst_size_spread_table[look], g_random_burst_size_spread_table[look]);
        part_create_orbiting_effect(g_burst_origin_position, radius, angle, z, size, g_orbit_effect_radius_table[look], g_orbit_effect_life_min + math_random_int_below(g_orbit_effect_life_max - g_orbit_effect_life_min), vars->kinds[look], look, g_orbit_effect_name_table[look]);
    }
}

extern CameraSystem g_camera_l18;
extern int g_ring_effect_count_table __attribute__((sda));
extern int g_ring_effect_arg_a __attribute__((sda));
extern int g_ring_effect_arg_b __attribute__((sda));
extern int g_ring_effect_arg_c __attribute__((sda));
extern char g_water_grid_data_l18[], g_effect_ring_data_a[], g_effect_ring_data_b[], g_effect_ring_data_c[];
extern void part_effect_callback(void);
extern void water_init_object_pal(void *), water_update_controller_pal(void *);

/* Updates a ring of linked effects (moby class 3929) by calling the shared effect code for the current state. It does nothing while the hero is in a special mode. (PAL version) */
void effect_ring_update_pal(Moby *moby) {
    DamoselEffectRingVars *vars;
    Moby *hero = g_hero.ship_moby;
    int effect_args[13], count;
    if (hero && hero->oclass == MOBY_CLASS_FIGHTER_JET && hero->state != MOBY_FREE && hero->state != MOBY_DELETED && g_hero.state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (!vars) return;
    if (vars->first_tile && moby->state && vars->region != -1 && !coll_point_inside_region(g_camera_l18.pos, vars->region)) return;
    count = 1;
    if (vars->tile_group != -1) count = (&g_ring_effect_count_table)[vars->tile_group];
    count += vars->first_tile;
    effect_args[0]=0x12;
    effect_args[1]=count;
    effect_args[8]=(int)&g_ring_effect_arg_b;
    effect_args[9]=(int)&g_ring_effect_arg_c;
    effect_args[2]=(int)g_water_grid_data_l18;
    effect_args[3]=(int)g_effect_ring_data_a;
    effect_args[4]=(int)&g_ring_effect_arg_a;
    effect_args[5]=(int)&g_ring_effect_count_table;
    effect_args[6]=(int)g_effect_ring_data_b;
    effect_args[7]=(int)g_effect_ring_data_c;
    effect_args[10]=(int)moby;
    effect_args[11]=(int)part_effect_callback;
    effect_args[12]=(int)gfx_add_draw_callback_third;
    switch(moby->state) {
    case 0: water_init_object_pal(effect_args); water_add_splash_entry(moby, vars->splash_height);
    case 1: water_update_controller_pal(effect_args); break;
    case 2: water_advance_controller_state(effect_args); break;
    }
    water_update_ripple_patches(effect_args);
}
