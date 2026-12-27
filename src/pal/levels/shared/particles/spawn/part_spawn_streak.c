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
} L04Vector;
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
void *part_spawn_streak_pal(void *position, void *direction, u32 duration, f32 width) {
    Particle *particle = (u32)part_alloc(0x5F);
    L04Vector *streak;
    f32 trail[4];

    if ((u32)particle != 0) {
        particle->color = 0x7F003CFF;
        *(u32 *)&particle->size = 0x7F003CFF;
        particle->draw_range = (u8)(FloatToInt(2.0f) + 0x20);
        particle->blend = 0x48;
        particle->shape = 3;
        streak = (L04Vector *)&particle->data[16];
        particle->texture = *(u8 *)g_part_tex_streak;
        streak->v = *(VecQuad *)direction;
        *(f32 *)((u8 *)streak + 0xC) = width;
        vec_copy(particle->position, position);
        vec_scale_to_length(trail, streak, 0.5f);
        FastVecSub((float *)particle->data, position, trail);
        particle->timer = (u16)duration;
        particle->position[3] = 0.005f;
        particle->spin = (u8)((u16)particle->timer - 4);
        *(f32 *)&particle->data[12] = 1.0f;
    }
    return (u32)particle;
}
