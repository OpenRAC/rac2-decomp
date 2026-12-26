/* func_L00_002CAB08 (648 bytes, 27 places), in its own unit.
 * Arm 11 returns from inside its test; the later arms are one if/else chain that joins at a
 * single `return 1`, so flow puts a `(use (const_int 0))` after the final (7) arm's call and
 * jump2 cross-jumps arms 10, 16, 13 and 15 into arm 11's call while arm 7 keeps its own, as
 * retail does. The early failures share `fail:` at the end. The byte at 0x001A7AFA is read as
 * D_001A7AF8[2] (the declaration of func_L00_002CB3A8's unit): a symbol-plus-offset .sdata
 * address is neither split nor a one-insn operand, so it stays the tied lui/lbu macro outside
 * the preceding branch's delay slot, as in all 192 retail reads of that byte. */
#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern unsigned int g_pad_pressed_flags[];
extern int ref_L00_002CAB08_00(int, int);

extern int hero_get_step_offset_from_direction(void);
extern int pad_presses_within_frames(int, int, int, int);
extern int PadPressedWithin(int, int, int *);
extern int hero_slot_item_id(int);
extern unsigned char g_item_owned_flags[] MACRO_ADDR;

/* Picks which jump or roll move the hero starts from the buttons and speed, or fails if none fits. */
int hero_choose_jump_or_roll_move(void)
{
    int offset;
    if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) return 0;
    offset = hero_get_step_offset_from_direction();
    if ((g_pad_pressed_flags[0] & 8) && offset > 0 && pad_presses_within_frames(0x40, 0x1F000, offset + 5, offset)) {
        ref_L00_002CAB08_00(11, 1);
        return 1;
    }
    if (g_hero.state_timer < 7) return 0;
    if (PadPressedWithin(0x40, 9, 0)) {
        if (hero_slot_item_id(3) == ITEM_HELI_PACK && g_item_owned_flags[ITEM_HELI_PACK] != 0 && g_hero.pack_disabled == 0 &&
            (2.5f < g_hero.wall_probe_distance || g_hero.wall_normal_pitch < 0.785398244857788086f) &&
            0.7f < g_hero.stick_magnitude && 0.015000000596046448f < g_hero.motion.forward_speed)
            ref_L00_002CAB08_00(10, 1);
        else if (hero_slot_item_id(3) == ITEM_THRUSTER_PACK && g_hero.pack_disabled == 0 && 0.7f < g_hero.stick_magnitude &&
                 (2.5f < g_hero.wall_probe_distance || g_hero.wall_is_crate != 0) &&
                 0.015000000596046448f < g_hero.motion.forward_speed) {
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
