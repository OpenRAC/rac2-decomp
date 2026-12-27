#include "common.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/hero.h"
#include "structs/water_pool.h"

extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;
extern void STUB_printf(void *, int, int, int, int);
extern char g_str_water_controller_fmt[];
extern LevelPath *g_paths_l04[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#define MACRO_ADDR __attribute__((section(".sdata")))
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */
void water_update_controller_pal(WaterBody *water) {
    WaterControl *control = water->moby->pvars;
    float x, y, half, r;

    if (water->moby->command >= control->shots_to_freeze) {
        STUB_printf(g_str_water_controller_fmt, water->moby->uid,
                      water->moby->oclass, water->moby->command,
                      control->shots_to_freeze);
        water->moby->state = 2;
        water->moby->command = 0;
        control->freeze_timer = 50;
        control->is_frozen ^= 1;
        water_select_table_slot(water->moby, water->models, water->model_words);
        if (control->first_tile >= 0 && !control->is_frozen) {
            int i;
            for (i = control->first_tile; i < water->tile_end; i++) {
                r = math_random_float_range(-4.0f, 4.0f);
                x = water->tiles[i].x;
                x += r;
                y = water->tiles[i].y + math_random_float_range(-4.0f, 4.0f);
                RippleDisturb(&water->tiles[i], 1, 1,
                                     x, y, 1.0f, -0.05f);
            }
        }
    }
    if (control->is_frozen) return;
    if (control->path != -1) {
        LevelPath *p = g_paths_l04[control->path];
        if (point_in_path_xy(g_hero.motion.pos, p->points, p->count))
            g_hero.water_surface_z = water->moby->position[2];
    }
    half = (control->high_z - control->low_z) * 0.5f;
    water->moby->position[2] =
        control->low_z + (FastCos(control->wave_angle) * half + half);
    if ((u32)g_hero.state.control_mode != 20 && (u32)g_hero.state.control_mode != 25 &&
        (u32)g_hero.state.current != HERO_STATE_DYING && (u32)g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        (u32)g_hero.state.current != HERO_STATE_BURN_DEATH)
        control->wave_angle = FastAddRotations(control->wave_angle, control->wave_speed);
    if (control->first_tile >= 0 && !math_random_int_below(200)) {
        int i;
        for (i = control->first_tile; i < water->tile_end; i++) {
            r = math_random_float_range(-4.0f, 4.0f);
            x = water->tiles[i].x;
            x += r;
            y = water->tiles[i].y + math_random_float_range(-4.0f, 4.0f);
            RippleDisturb(&water->tiles[i], 1, 1,
                                 x, y, 1.0f, -0.05f);
        }
    }
}
