#include "common.h"
#include "structs/path.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/hero.h"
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
void water_update_controller_pal(char *moby) {
    char *vars = *(char **)((u8 *)*(char **)((u8 *)moby + 0x28) + 0x68);
    float x, y, half, jitter;

    if (*(unsigned char *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0xBC) >= *(unsigned char *)((u8 *)vars + 0x15)) {
        STUB_printf(g_str_water_controller_fmt, *(short *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0xB2),
                      *(short *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0xAA), *(unsigned char *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0xBC),
                      *(unsigned char *)((u8 *)vars + 0x15));
        *(unsigned char *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0x20) = 2;
        *(unsigned char *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0xBC) = 0;
        *(short *)((u8 *)vars + 0x16) = 50;
        *(unsigned char *)((u8 *)vars + 0x14) ^= 1;
        water_select_table_slot(*(char **)((u8 *)moby + 0x28), *(int *)((u8 *)moby + 0x1C), *(int *)((u8 *)moby + 0x18));
        if (*(int *)((u8 *)vars + 0x10) >= 0 && !*(unsigned char *)((u8 *)vars + 0x14)) {
            int i;
            for (i = *(int *)((u8 *)vars + 0x10); i < *(int *)((u8 *)moby + 4); i++) {
                jitter = math_random_float_range(-4.0f, 4.0f);
                x = *(float *)((u8 *)*(char **)((u8 *)moby + 8) + i * 0x1190);
                x += jitter;
                y = *(float *)((u8 *)*(char **)((u8 *)moby + 8) + i * 0x1190 + 4) + math_random_float_range(-4.0f, 4.0f);
                RippleDisturb(*(char **)((u8 *)moby + 8) + i * 0x1190, 1, 1,
                                     x, y, 1.0f, -0.05f);
            }
        }
    }
    if (*(unsigned char *)((u8 *)vars + 0x14)) return;
    if (*(int *)((u8 *)vars + 0x20) != -1) {
        LevelPath *path = g_paths_l04[*(int *)((u8 *)vars + 0x20)];
        if (point_in_path_xy(g_hero.motion.pos, path->points, path->count))
            *(float *)((u8 *)((Hero *)&g_hero) + 0x330) = *(float *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0x18);
    }
    half = (*(float *)(vars) - *(float *)((u8 *)vars + 4)) * 0.5f;
    *(float *)((u8 *)*(char **)((u8 *)moby + 0x28) + 0x18) =
        *(float *)((u8 *)vars + 4) + (FastCos(*(float *)((u8 *)vars + 8)) * half + half);
    if ((u32)g_hero.state.control_mode != 20 && (u32)g_hero.state.control_mode != 25 &&
        (u32)g_hero.state.current != HERO_STATE_DYING && (u32)g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        (u32)g_hero.state.current != HERO_STATE_BURN_DEATH)
        *(float *)((u8 *)vars + 8) = FastAddRotations(*(float *)((u8 *)vars + 8), *(float *)((u8 *)vars + 0xC));
    if (*(int *)((u8 *)vars + 0x10) >= 0 && !math_random_int_below(200)) {
        int i;
        for (i = *(int *)((u8 *)vars + 0x10); i < *(int *)((u8 *)moby + 4); i++) {
            jitter = math_random_float_range(-4.0f, 4.0f);
            x = *(float *)((u8 *)*(char **)((u8 *)moby + 8) + i * 0x1190);
            x += jitter;
            y = *(float *)((u8 *)*(char **)((u8 *)moby + 8) + i * 0x1190 + 4) + math_random_float_range(-4.0f, 4.0f);
            RippleDisturb(*(char **)((u8 *)moby + 8) + i * 0x1190, 1, 1,
                                 x, y, 1.0f, -0.05f);
        }
    }
}
