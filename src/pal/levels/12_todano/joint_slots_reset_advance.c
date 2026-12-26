#include "common.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/text.h"
#include "game/math.h"

#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
extern u8 g_hero_prev_position[];
extern u8 g_hero_l12_state_records[];
extern s32 func_315148();
extern s32 func_32D988();
extern s32 FastDecTimer(void *arg0);
extern void gfx_update_color_fade_pal(void *arg0, void *arg1);
extern s32 func_3205F8(void *arg0, s32 arg1, s32 arg2);
extern s32 func_364DF8(s32 arg0, s32 arg1, void *arg2);
extern f32 func_2F2950(f32 x, f32 y);
extern s32 g_moby_list_start __attribute__((sda));
extern s32 D_L12_001B2E9C_2;
extern u16 *g_moby_l12_group_lists[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f, g_pad_held_flags;
extern u8 g_requirement_queue[];
extern s32 *g_path_zone_table[];

/* Resets the measured slot state and re-arms the primitive. */
void joint_slots_reset_advance_pal(Moby *moby) {
    MutantSquirrelVars *vars = moby->pvars;
    u16 counter;

    gfx_update_color_fade_pal(moby, (u8 *)vars + 0x50);
    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    joint_turn_update(moby, &vars->joint1_turn, 1, 0.0432f, 0.43200004f);
    joint_turn_update(moby, &vars->joint0_turn, 0, 0.0432f, 0.43200004f);
}

