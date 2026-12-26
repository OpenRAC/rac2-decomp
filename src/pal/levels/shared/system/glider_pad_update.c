#include "common.h"
#include "game/math.h"

#include "structs/moby.h"
extern s32 g_current_map_index __attribute__((sda));
extern s32 g_cutscene_l08_active_flag[] __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));
extern u8 g_mystic_manipulator_data[] __attribute__((sda));
extern s32 level_get_saved_count(void);
extern u8 g_player_stats[] __attribute__((sda));
extern u8 g_mystic_state[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern u8 g_request_l08_queue[];

/* One resident word, two states, and a 16-byte table entry: hands the entry to
   math_store_angle_update_result with an alpha of 0x3D7A35E0. */
/* Updates a Glider Pad: draws its glow effect once it has its data (PAL: different glow angle). */
void glider_pad_update_pal(Moby *moby)
{
    s32 effect_data = (s32)moby->pvars;

    if (effect_data == 0)
        return;
    math_store_angle_update_result(moby, effect_data, 0x80AAAAD2, 0x80396464, 0.07330384f);
}
