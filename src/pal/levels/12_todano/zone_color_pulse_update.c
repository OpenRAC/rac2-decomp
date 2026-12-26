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
extern s32 g_burst_piece_effect_id __attribute__((sda));
extern f32 g_burst_offset_x __attribute__((sda));
extern f32 g_burst_offset_y __attribute__((nosda));
extern f32 g_burst_offset_z __attribute__((nosda));
extern u8 *g_moby_list_start MACRO_ADDR;
extern s32 g_frame_l12_counter __attribute__((sda));
extern u8 *g_tracked_object_ptr __attribute__((nosda));
extern u8 *g_second_tracked_object __attribute__((nosda));
extern int second_tracked_object_is_open(void);
extern s32 g_explosion_piece_effect __attribute__((sda));
extern f32 g_explosion_piece_table_c[] SDATA(g_explosion_piece_table_c);
extern f32 g_explosion_piece_table_b[] SDATA(g_explosion_piece_table_b);
extern f32 g_explosion_piece_offsets[] SDATA(g_explosion_piece_offsets);

/* Pulses the colour of a linked moby. When the hero walks into its zone, it turns the linked moby off and wakes up a third one (PAL: 50 Hz timings). */
void zone_color_pulse_update_pal(Moby *moby)
{
    ZoneColorPulseVars *vars = moby->pvars;
    u8 *linked;
    u8 *target;
    f32 phase, period;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        linked = g_moby_list_start + (vars->linked_moby << 8);
        if (linked[0x31] != 0) {
            phase = IntToFloat(g_frame_l12_counter % 50);
            period = IntToFloat(50);
            phase *= (2 * PI);
            phase /= period;
            *(s32 *)(linked + 0x78) = PulseColor(0x802020A0, 0x80202050, phase - 3.1415927f);
        }
        if (vars->cuboid_index == -1)
            break;
        target = g_tracked_object_ptr;
        if (target != 0) {
            if (IsPointInCuboid(target + 0x10, vars->cuboid_index)) {
                *(s32 *)(linked + 0x78) = 0x80A02020;
                moby_set_state(moby, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(g_moby_list_start + (vars->linked_moby_2 << 8), 1);
            }
        } else if (second_tracked_object_is_open()) {
            if (IsPointInCuboid(g_second_tracked_object + 0x10, vars->cuboid_index)) {
                *(s32 *)(linked + 0x78) = 0x80A02020;
                moby_set_state(moby, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(g_moby_list_start + (vars->linked_moby_2 << 8), 1);
            }
        }
        break;
    }
}
