#include "common.h"
#include "structs/particle.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

#include "structs/vector.h"
extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;
typedef struct {
    VecQuad v;
} Vector;
extern u32 g_part_tex_streak;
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

/* Spawns a streak particle (record kind 0x5F) that trails back from a position along a direction (PAL). */
void *part_spawn_streak_pal(void *position, void *spawn_vel, u32 life_time, f32 effect_size) {
    Particle *new_effect = (u32)part_alloc(PARTICLE_STRETCHED_STREAK);
    Vector *vel_block;
    f32 half_velocity[4];

    if ((u32)new_effect != 0) {
        new_effect->color = 0x7F003CFF;
        *(u32 *)&new_effect->size = 0x7F003CFF;
        new_effect->draw_range = (u8)(FloatToInt(2.0f) + 0x20);
        new_effect->blend = 0x48;
        new_effect->shape = 3;
        vel_block = (Vector *)&new_effect->data[16];
        new_effect->texture = *(u8 *)g_part_tex_streak;
        vel_block->v = *(VecQuad *)spawn_vel;
        *(f32 *)((u8 *)vel_block + 0xC) = effect_size;
        vec_copy(new_effect->position, position);
        vec_scale_to_length(half_velocity, vel_block, 0.5f);
        FastVecSub((float *)new_effect->data, position, half_velocity);
        new_effect->timer = (u16)life_time;
        new_effect->position[3] = 0.005f;
        new_effect->spin = (u8)((u16)new_effect->timer - 4);
        *(f32 *)&new_effect->data[12] = 1.0f;
    }
    return (u32)new_effect;
}
