#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/hero.h"

#include "structs/pad.h"
#include "structs/hero.h"
#include "enums/item_id.h"
extern int ref_L00_002CAB08_00(int, int);
extern int hero_get_step_offset_from_direction_pal(void);
extern int pad_presses_within_frames(int, int, int, int);
extern unsigned char g_item_owned_flags[] MACRO_ADDR;

/* Picks which jump or roll move the hero starts from the buttons and speed, or fails if none fits. */
int hero_choose_jump_or_roll_move_pal(void)
{
    int offset;
    if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) return 0;
    offset = hero_get_step_offset_from_direction_pal();
    if ((g_pad_state.held & PAD_R1) && offset > 0 && pad_presses_within_frames(0x40, 0x1F000, offset + 4, offset)) {
        ref_L00_002CAB08_00(11, 1);
        return 1;
    }
    if (g_hero.state_timer < 6) return 0;
    if (PadPressedWithin(PAD_CROSS, 7, 0)) {
        if (hero_slot_item_id(3) == ITEM_HELI_PACK && g_item_owned_flags[ITEM_HELI_PACK] != 0 && g_hero.pack_disabled == 0 &&
            (2.5f < g_hero.wall_probe_distance || g_hero.wall_normal_pitch < DEG(45)) &&
            0.7f < g_hero.stick_magnitude && PAL_SPEED(PER_SEC(0.9f)) < g_hero.motion.forward_speed)
            ref_L00_002CAB08_00(10, 1);
        else if (hero_slot_item_id(3) == ITEM_THRUSTER_PACK && g_hero.pack_disabled == 0 && 0.7f < g_hero.stick_magnitude &&
                 (2.5f < g_hero.wall_probe_distance || g_hero.wall_is_crate != 0) &&
                 PAL_SPEED(PER_SEC(0.9f)) < g_hero.motion.forward_speed) {
            if (g_hero.long_jump_lockout != 0) return 1;
            ref_L00_002CAB08_00(16, 1);
        } else if (hero_slot_item_id(3) == ITEM_THRUSTER_PACK && g_hero.pack_disabled == 0)
            ref_L00_002CAB08_00(13, 1);
        else if (hero_slot_item_id(3) == ITEM_HELI_PACK && g_hero.pack_disabled == 0 && g_item_owned_flags[ITEM_HELI_PACK] != 0)
            ref_L00_002CAB08_00(15, 1);
        else
            ref_L00_002CAB08_00(7, 1);
        return 1;
    }
    return 0;
}
