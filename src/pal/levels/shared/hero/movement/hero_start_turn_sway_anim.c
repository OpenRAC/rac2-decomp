#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

#include "structs/hero.h"
extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;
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

/* Starts the hero's turn-and-sway animation when in the matching state (PAL). */
void hero_start_turn_sway_anim_pal(void) {
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER)
        return;
    moby_bob((u32)g_hero.moby, &g_hero.bob_phase, &g_hero.bob_offset,
                  0.3f, 0.13962635f, -1.0f);
}

/* Starts the second hero sway animation when in the matching state (PAL). */
void hero_start_second_sway_anim_pal(void) {
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER)
        return;
    moby_wobble((u32)g_hero.moby, &g_hero.rock_phase_a, &g_hero.rock_phase_b,
                  DEG(10), PAL_SPEED(PER_SEC(DEG(90))), 0.04188791f);
}
