#include "common.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "pvars/rising_platform3826.h"
#include "pvars/rising_platform_sound.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern s32 func_2AF870(u8 *);
extern u32 g_moby_pool_start_l13[] __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern s32 g_current_map_index __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern s32 func_2AF870(u8 *);
extern u8 g_str_rising_platform_sound[];

/* Platform that sinks 6 units once its trigger moby reaches state 2, with a sound. */
void rising_l13_platform_update_pal(Moby *moby) {
    RisingPlatform3826Vars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->base_z = moby->position[2];
        vars->goal_z = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 state_value = *((u8 *)g_moby_pool_start_l13[0] + (vars->trigger_index << 8) + 0x20);
        if (state_value == 2) {
            PlayMobySound(0, 0, moby);
            moby->state = state_value;
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)(&vars->rise_velocity), vars->goal_z,
                      PAL_ACCEL(PER_SEC_SQ(6)), PAL_ACCEL(PER_SEC_SQ(6)), 0.24000001f);
    }
}

extern void STUB_printf(u8 *);
extern void STUB_printf(u8 *);

/* Platform that sinks 6 units once its trigger moby reaches state 2 (silent variant that only prints). */
void rising_platform_sound_update_pal(Moby *moby) {
    RisingPlatformSoundVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->base_z = moby->position[2];
        vars->goal_z = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 state_value = *((u8 *)g_moby_pool_start_l13[0] + (vars->trigger_index << 8) + 0x20);
        if (state_value == 2) {
            moby->state = state_value;
            STUB_printf(g_str_rising_platform_sound);
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)(&vars->rise_velocity), vars->goal_z,
                    PAL_ACCEL(PER_SEC_SQ(6)), PAL_ACCEL(PER_SEC_SQ(6)), 0.24000001f);
    }
}
