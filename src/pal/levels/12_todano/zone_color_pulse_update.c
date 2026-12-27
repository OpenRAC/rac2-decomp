#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"

#include "pvars/zone_color_pulse.h"
#include "structs/moby.h"
extern f32 g_burst_piece_params_a[] SDATA(g_burst_piece_params_a);
extern f32 g_burst_piece_params_b[] SDATA(g_burst_piece_params_b);
extern f32 g_burst_piece_params_c[] SDATA(g_burst_piece_params_c);
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern s32 g_level_frame_count_l12 __attribute__((sda));
extern u8 *g_hud_timer_a_state_l12 __attribute__((nosda));
extern u8 *g_second_tracked_object __attribute__((nosda));
extern int second_tracked_object_is_open(void);
extern f32 g_explosion_piece_table_c[] SDATA(g_explosion_piece_table_c);
extern f32 g_explosion_piece_table_b[] SDATA(g_explosion_piece_table_b);
extern f32 g_explosion_piece_offsets[] SDATA(g_explosion_piece_offsets);

/* Pulses the colour of a linked moby. When the hero walks into its zone, it turns the linked moby off and wakes up a third one (PAL: 50 Hz timings). */
void zone_color_pulse_update_pal(Moby *moby)
{
    ZoneColorPulseVars *vars = moby->pvars;
    Moby *linked;
    u8 *target;
    f32 phase, period;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        linked = &g_moby_pool_start_l12[vars->linked_moby];
        if (linked->in_view != 0) {
            phase = IntToFloat(g_level_frame_count_l12 % 50);
            period = IntToFloat(50);
            phase *= (2 * PI);
            phase /= period;
            linked->glow_color = PulseColor(0x802020A0, 0x80202050, phase - 3.1415927f);
        }
        if (vars->cuboid_index == -1)
            break;
        target = g_hud_timer_a_state_l12;
        if (target != 0) {
            if (IsPointInCuboid(target + 0x10, vars->cuboid_index)) {
                linked->glow_color = 0x80A02020;
                moby_set_state(moby, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(&g_moby_pool_start_l12[vars->linked_moby_2], 1);
            }
        } else if (second_tracked_object_is_open()) {
            if (IsPointInCuboid(g_second_tracked_object + 0x10, vars->cuboid_index)) {
                linked->glow_color = 0x80A02020;
                moby_set_state(moby, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(&g_moby_pool_start_l12[vars->linked_moby_2], 1);
            }
        }
        break;
    }
}
