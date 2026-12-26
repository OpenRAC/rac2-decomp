#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/hero.h"
extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern u32 FastDecTimer(u8 *);
extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern f32 math_approach_with_velocity(f32 *position, f32 target, f32 *velocity,
                         f32 acceleration, f32 damping, f32 limit, s32 direction);
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;
extern s32 func_001163B0(void);
extern u8 *g_part_tex_joint_follow[];
extern f32 g_water_texture_coords[];
extern f32 g_water_base_texture_coords[];
extern s32 g_water_scroll_flags[];
extern f32 func_30F3A0(f32 x);
extern f32 func_30F3B8(f32 x);
extern f32 func_30FE40(f32 a, f32 b);
extern u32 FastDecTimer(u8 *ptr);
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
extern u32 g_running_total __attribute__((sda));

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
                  0.174532949924469f, 0.031415932f, 0.04188791f);
}
