#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/math.h"

#include "structs/moby.h"
extern u8 g_hero_prev_position[];
extern u8 g_hero_l12_state_records[];
extern s32 g_moby_list_start __attribute__((sda));
extern s32 D_L12_001B2E9C_2;
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f;
extern u8 g_requirement_queue[];
extern s32 *g_path_zone_table[];

/* Advances the measured state machine of the given object. */
void rising_object_update_pal(Moby *moby) {
    switch (moby->state) {
    case 0:
        if (flag_is_third_pending_set(moby) != 0)
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->position[2] < 160.0f)
            moby->position[2] = moby->position[2] + PAL_SPEED(PER_SEC(5));
        break;
    }
}
