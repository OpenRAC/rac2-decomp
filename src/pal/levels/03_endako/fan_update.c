#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/voice.h"
#include "structs/moby.h"
extern f32  g_fan_rotation_rate __attribute__((sda));
extern f32  func_2EF670(f32 moby, f32 a1);
extern f32  func_2EF110(f32 *moby);
extern f32 g_fan_float_table[] SDATA(D_L03_001B0350);
extern f32 g_trail_projectile_scale __attribute__((sda));
extern u32 g_shared_record_pending;
extern u8  *g_moby_record_base;
extern s32  g_ant_bridge_divisor __attribute__((sda));
extern f32  g_ant_bridge_angle_limit __attribute__((sda));
extern s32  g_camera_trigger_active __attribute__((sda));
extern f32 math_approach_target_with_direction_mode(char *moby, f32 *a1, f32 a3, f32 a4, f32 a5, f32 a6, s32 a2);

/* Spins a fan at a random speed set when it starts. (PAL) */
void fan_l03_update_pal(Moby *moby)
{
    if (moby->in_view == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->command = (u8)math_random_int_range(5, 10);
        if (math_random_int_below(2) != 0) {
            moby->command += 15;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = FastAddRotations(moby->rot[2],
            g_fan_rotation_rate * 0.0003490659f * (f32)(moby->command - 15));
        break;
    }
}
