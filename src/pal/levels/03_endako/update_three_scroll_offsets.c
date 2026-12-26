#include "common.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/three_scroll_offsets.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern f32  g_fan_rotation_rate __attribute__((sda));
extern s32  func_31BA30(s32 moby, s32 a1);
extern s32  func_31B9F0(s32 moby);
extern f32  func_2F0000(f32 moby, f32 a1);
extern void moby_build_effect_packet(char *moby);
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

/* case 0 makes the object opaque and moves it to state 1; case 1 scrolls the three
   offsets in its vars by the table's rates per frame (wrapping below -1) and queues
   its draw callback with the object as argument (AddDrawCallback in rac1-decomp) */
void UpdateThreeScrollOffsets_pal(Moby *moby)
{
    s32 state = moby->state;
    ThreeScrollOffsetsVars *vars = moby->pvars;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        vars->unk_00C = 1;
        break;
    case 1: {
        f32 *dst = (f32 *)vars;
        f32 *src = g_fan_float_table;
        s32 i;

        for (i = 2; i >= 0; i--) {
            f32 offset = *dst - *src * 0.020000001f;

            *dst = offset;
            if (offset < -1.0f)
                *dst = offset + 1.0f;
            src++;
            dst++;
        }
        gfx_add_draw_callback_first(moby_build_effect_packet, moby);
        break;
    }
    }
}
