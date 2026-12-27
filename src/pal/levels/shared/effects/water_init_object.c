#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/particles.h"
#include "structs/water_pool.h"

extern int water_register_model_header(u32 a0, u32 a1, u32 a2, u32 a3, s32 t0);
extern void water_start_ripple_patch(u32 a0, u32 a1, f32 f12, f32 f13, f32 f14,
                              f32 f15);

/* Sets up the water object, builds its ripple patches and drops a few random ripples (PAL). */
void water_init_object_pal(u8 *setup) {
    WaterControl *vars = *(u8 **)(*(u32 *)(setup + 0x28) + 0x68);
    f32 rippleX;
    f32 rippleY;
    s32 i;
    s32 j;

    *(u8 *)(*(u32 *)(setup + 0x28) + 0xBC) = 0;
    *(u16 *)(*(u32 *)(setup + 0x28) + 0x34) |= 1;
    *(u16 *)(*(u32 *)(*(u32 *)(setup + 0x28) + 0x24) + 0x46) = 0x12;
    vars->shots_to_freeze = 0x19;
    vars->wave_angle = vars->wave_angle * 0.017453294f;
    vars->wave_speed = vars->wave_speed * 0.0003490659f;
    water_register_model_header(*(u32 *)(setup + 0x28), *(u32 *)(setup + 0x20),
                      *(u32 *)(setup + 0x24), *(u32 *)(setup + 0x1C),
                      *(s32 *)(setup + 0x18));
    water_select_table_slot(*(u32 *)(setup + 0x28), *(u32 *)(setup + 0x1C),
                      *(s32 *)(setup + 0x18));
    if (vars->first_tile == 0) {
        *(u8 *)(*(u32 *)(setup + 0x28) + 0x30) = 0xFF;
        water_clear_ripple_grids(*(u8 **)(setup + 0x8), *(s32 *)(setup + 0x0));
        water_normalize_table(1.0f);
        level_setup_lighting(*(u8 **)(setup + 0x8), *(u32 *)(setup + 0xC),
                          *(u32 *)(setup + 0x0));
        water_process_patches(*(u8 **)(setup + 0x8), *(u32 *)(setup + 0xC),
                          *(u32 *)(setup + 0x0));
        water_link_neighbor_patches(*(u8 **)(setup + 0x8), *(u32 *)(setup + 0x0));
        water_copy_halfword_to_patches(*(u8 **)(setup + 0x8), *(u16 **)(setup + 0x10),
                          *(s32 *)(setup + 0x0));
        if (vars->is_frozen == 0) {
            for (i = 0; i < *(s32 *)(setup + 0x0); i++) {
                for (j = 0; j < 2; j++) {
                    rippleX = *(f32 *)(i * 0x1190 + *(s32 *)(setup + 0x8)) +
                        math_random_float_range(-6.0f, 6.0f);
                    rippleY = *(f32 *)(i * 0x1190 + *(s32 *)(setup + 0x8) + 0x4) +
                        math_random_float_range(-6.0f, 6.0f);
                    water_start_ripple_patch(*(u32 *)(setup + 0x8), *(u32 *)(setup + 0x0),
                                      rippleX, rippleY, 2.0f, 0.2f);
                }
            }
        }
    }
    *(u16 *)(*(u32 *)(setup + 0x28) + 0x32) = 0;
    *(u8 *)(*(u32 *)(setup + 0x28) + 0x20) = 1;
}
