#include "common.h"
#include "game/moby.h"
#include "game/save.h"
/* menu_update_pause_pal, the PAL copy of menu_update_pause: the same C, where rename process_unlock_code_input becomes process_unlock_code_input_pal; rename menu_update_pause_widgets becomes menu_update_pause_widgets_pal; rename menu_handle_pause_fade_timer becomes menu_handle_pause_fade_timer_pal; rename UpdateSoundVoices becomes UpdateSoundVoices_pal; rename menu_close_and_save_choices becomes menu_close_and_save_choices_pal. */
#include "structs/menu.h"
#include "structs/memcard.h"
#include "structs/hero.h"

extern int g_frame_counter_3 MACRO_ADDR __attribute__((sda));
extern int g_screen_height MACRO_ADDR __attribute__((sda));
/* Frozen Batch A A15-struct-pad-20; acknowledged claim 6d4515f9ca5619f8d02349c6c2ad116dc989f5a4c317c4d31105f9a9271aa080. */
typedef unsigned char BatchA_A15_u8;

extern BatchA_A15_u8 g_menu_block_fields[];

/* Frozen Batch A A10-twin-base-32; acknowledged claim b588059f8808a6607867ee41ec367b24cfb85d2f4cc33273a4392842e34233d5. */
typedef unsigned char BatchA_A10_u8;

extern BatchA_A10_u8 g_menu_block_fields_a[];

extern BatchA_A10_u8 g_menu_block_fields_b[];

typedef int BatchA_A12_s32;

typedef struct { BatchA_A12_s32 a; BatchA_A12_s32 b; } BatchA_A12_BatchA24;

extern BatchA_A12_BatchA24 g_pause_menu_batch;

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls resident_choice_list_draw()
 *   - Calls DoGifPaging()
 *   - Restores RA from stack
 *   - Returns 0
 */
/*
 * Function: helpdesk_page_draw
 *
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls SetupGifPaging(0) (with zero argument)
 * - Calls resident_helpdesk_screen_draw()
 * - Calls DoGifPaging()
 * - Restores return address
 * - Returns 0
 *
 * Notes:
 * - The function follows standard MIPS ABI prologue/epilogue.
 * - Delay slots are filled with NOP or argument setup as seen in disassembly.
 * - No local variables used.
 * - All external function addresses come from the assigned externals list.
 */

/* External functions declared with exact aliases from task.externals */

extern MenuSystem g_menu_system;

/* Uploads the saved screen image back to VRAM in 0x4000-byte strips (0x600 bytes per
   line of the current height), from the start buffer or, when a0 is set, ending at
   0x3FB000, after setting the restore mode (2 with a0, else 1) and bumping the frame
   counter. */
/* The menu entries are 0x50 apart; g_small_data_value holds the selection and g_frontend_done_flag
 * whether it is enabled. Both scalars and the enable flags are small data: the
 * -G0 compiler addresses them absolutely, and $gp-relative only in delay slots. */
typedef struct { unsigned char value; } ResidentFlag;
extern ResidentFlag g_unlock_flag_a __attribute__((sda));
extern ResidentFlag g_unlock_flag_b __attribute__((sda));
extern ResidentFlag g_unlock_flag_c __attribute__((sda));
extern ResidentFlag g_unlock_flag_d __attribute__((sda));
extern ResidentFlag g_unlock_flag_e __attribute__((sda));

extern int menu_handle_step_simple(int);


typedef struct {
    char reserved00[0x10];
    int flags;
} ToggleState;

extern MenuGrid g_menu_cursor_object;
extern ToggleState *g_menu_flag_target;
/* Like part_update_drift with a second vector at +0x30 scaled into the motion. Its
 * address e is an integer: retail loads that vector's last two words only after
 * the first vector is stored, the order alias analysis gives an untraced base. */
/* A15-struct-pad-20 freshly exact-verified under family reservation */
/* A10-twin-base-32 freshly exact-verified under family reservation */
/* reads two object fields, forms centre plus and minus half of a third, and issues two five-argument draw calls taking an id-derived value and a fixed 64-bit attribute */
extern int g_save_menu_flags __attribute__((sda));
extern int g_load_progress_counter __attribute__((sda));
extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern void process_unlock_code_input_pal(void);
extern void menu_enter_pause_mode_two(void);
extern void menu_enter_pause_mode_three(void);
extern void menu_enter_pause_mode_four(void);
extern void menu_update_pause_widgets_pal(void);
extern void menu_handle_pause_fade_timer_pal(void);
extern int UpdateSoundVoices_pal(void);
extern void menu_close_and_save_choices_pal(void);

/* Per-frame update of the pause menu: counts frames, polls the memory card, runs the handler for the current mode and updates sound (PAL). */
void menu_update_pause_pal(void)
{
    g_menu_system.update_count = g_menu_system.update_count > 31999 ? 32000 : g_menu_system.update_count + 1;
    g_menu_system.redraws = 0;
    if (g_menu_system.select_cooldown) --g_menu_system.select_cooldown;
    if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) ++g_menu_system.card_idle_frames;
    else g_menu_system.card_idle_frames = 0;
    process_unlock_code_input_pal();
    if ((g_save_menu_flags & 1) && g_menu_system.state == 4 && g_load_progress_counter >= 8) {
        if (!request_begin_slot(4, 1, 1, (int)g_menu_system.current, 0)) return;
    }
    switch (g_menu_system.state) {
    case 1: menu_enter_pause_mode_two(); break;
    case 2: menu_enter_pause_mode_three(); break;
    case 3: menu_enter_pause_mode_four(); break;
    case 4: menu_update_pause_widgets_pal(); break;
    case 5:
        menu_handle_pause_fade_timer_pal();
        UpdateSoundVoices_pal();
        g_hero.move_lock_timer = 8;
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    moby_update_visible_objects();
    UpdateSoundVoices_pal();
    if (g_menu_system.close_request) menu_close_and_save_choices_pal();
}

void menu_enter_pause_mode_two(void);

/* A12-struct-2field-24 freshly exact-verified under family reservation */
void menu_enter_pause_mode_three(void);

void menu_enter_pause_mode_four(void);

void menu_handle_pause_fade_timer_pal(void);

/* menu_handle_mode_action reads $gp slots: it is defined in part_update_falling_drift.c. */

int menu_handle_step_simple(int mode);

/* Near miss: nonmatching/game/func_002CC550.c (316/316 bytes; the two address
   materialisations in the loop preheader keep a separate %hi temporary). */
