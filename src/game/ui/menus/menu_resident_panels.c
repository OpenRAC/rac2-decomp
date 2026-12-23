#include "include_asm.h"
#include "names.h"

extern int g_menu_level_choice;

/* Sets a stored level choice to -1, meaning nothing is selected. */
void menu_clear_level_choice(void)
{
    g_menu_level_choice = -1;
}

/* func_0029BCD8 is in 0029BCC8-g8.c. */

extern char *g_resident_data_base;
extern void hud_update_subobject_alt(void *);

/* Draws the first on-screen menu panel, if the menu system exists. */
void resident_hud_update_subobject_alt(void) {
    if (g_resident_data_base != 0)
        hud_update_subobject_alt(g_resident_data_base + 0x36F28);
}

extern int g_mission_menu_depth __attribute__((sda));
extern int g_mission_select_enabled __attribute__((sda));
extern int g_notice_owner;
extern void circle_menu_draw(void *);

/* Draws a menu panel, but only when the menu system exists and the game is in the right state. */
void resident_circle_menu_draw(void) {
    if (g_mission_menu_depth != 0 && g_notice_owner == 0 && g_mission_select_enabled != 0 && g_resident_data_base != 0)
        circle_menu_draw(g_resident_data_base + 0x3F138);
}

/* func_0029BF08 is in 0029BCC8-g8.c. */

/* Does nothing. */
void menu_no_op_a(void) {
}

extern void hud_update_subsystems(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_hud_update_subsystems(void) {
    if (g_resident_data_base != 0)
        hud_update_subsystems(g_resident_data_base + 0x36F28);
}

extern void hud_item_bolt_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_hud_item_bolt_draw(void) {
    if (g_resident_data_base != 0)
        hud_item_bolt_draw(g_resident_data_base + 0x36F28);
}

extern void list_menu_draw_centered_rows(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_list_menu_draw_centered_rows(void) {
    if (g_resident_data_base != 0)
        list_menu_draw_centered_rows(g_resident_data_base + 0x39140);
}

extern int UpdateMenuChoiceListWidgets(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_update_menu_choice_list_widgets(int value) {
    if (g_resident_data_base != 0)
        return UpdateMenuChoiceListWidgets(g_resident_data_base + 0x39140, value);
    return 0;
}

extern void item_grid_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_item_grid_menu_draw(void) {
    if (g_resident_data_base != 0)
        item_grid_menu_draw(g_resident_data_base + 0x39590);
}

extern void menu_screen_large_draw_parts(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_screen_large_draw_parts(void) {
    if (g_resident_data_base != 0)
        menu_screen_large_draw_parts(g_resident_data_base + 0x39A98);
}

extern int UpdateItemGridMenu(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_update_item_grid_menu(int value) {
    if (g_resident_data_base != 0)
        return UpdateItemGridMenu(g_resident_data_base + 0x39590, value);
    return 0;
}

extern int selection_menu_update_layout(void *, int, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_selection_menu_update_layout(int first, int second)
{
    if (g_resident_data_base != 0)
        return selection_menu_update_layout(g_resident_data_base + 0x39A98, first, second);
    return 0;
}

extern int mission_screen_place_parts(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_mission_screen_place_parts(int value) {
    if (g_resident_data_base != 0)
        return mission_screen_place_parts(g_resident_data_base + 0x3B1F0, value);
    return 0;
}

extern void mission_screen_draw_parts(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_mission_screen_draw_parts(void) {
    if (g_resident_data_base != 0)
        mission_screen_draw_parts(g_resident_data_base + 0x3B1F0);
}

extern int list_screen_layout(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_screen_layout(int value) {
    if (g_resident_data_base != 0)
        return list_screen_layout(g_resident_data_base + 0x3ADE8, value);
    return 0;
}

extern void list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_list_screen_draw(void) {
    if (g_resident_data_base != 0)
        list_screen_draw(g_resident_data_base + 0x3ADE8);
}

extern void map_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_map_screen_draw(void) {
    if (g_resident_data_base != 0)
        map_screen_draw(g_resident_data_base + 0x3B490);
}

extern int map_screen_update_layout(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_map_screen_update_layout(int value) {
    if (g_resident_data_base != 0)
        return map_screen_update_layout(g_resident_data_base + 0x3B490, value);
    return 0;
}

extern void radial_menu_destroy(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_radial_menu_destroy(void) {
    if (g_resident_data_base != 0)
        radial_menu_destroy(g_resident_data_base + 0x3B7C0);
}

extern int info_panel_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_info_panel_update(int value) {
    if (g_resident_data_base != 0)
        return info_panel_update(g_resident_data_base + 0x3B7C0, value);
    return 0;
}

extern void menu_screen_draw_parts(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_screen_draw_parts(void) {
    if (g_resident_data_base != 0)
        menu_screen_draw_parts(g_resident_data_base + 0x39F38);
}

extern int grid_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_grid_menu_update(int value) {
    if (g_resident_data_base != 0)
        return grid_menu_update(g_resident_data_base + 0x39F38, value);
    return 0;
}

extern void tab_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_tab_menu_draw(void) {
    if (g_resident_data_base != 0)
        tab_menu_draw(g_resident_data_base + 0x3BE08);
}

extern int tab_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_tab_menu_update(int value) {
    if (g_resident_data_base != 0)
        return tab_menu_update(g_resident_data_base + 0x3BE08, value);
    return 0;
}

/* Same as the other 3BE08 panel draw: draws the menu panel if the menu system exists. */
void resident_tab_menu_draw_alt(void) {
    if (g_resident_data_base != 0)
        tab_menu_draw(g_resident_data_base + 0x3BE08);
}

/* Same as the other 3BE08 panel update: updates the menu panel and returns its answer. */
int resident_tab_menu_update_alt(int value) {
    if (g_resident_data_base != 0)
        return tab_menu_update(g_resident_data_base + 0x3BE08, value);
    return 0;
}

extern void item_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_item_menu_draw(void) {
    if (g_resident_data_base != 0)
        item_menu_draw(g_resident_data_base + 0x3C108);
}

extern int item_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_item_menu_update(int value) {
    if (g_resident_data_base != 0)
        return item_menu_update(g_resident_data_base + 0x3C108, value);
    return 0;
}

extern void menu_draw_frame(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_draw_frame(void) {
    if (g_resident_data_base != 0)
        menu_draw_frame(g_resident_data_base + 0x3C440);
}

extern int simple_page_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_simple_page_update(int value) {
    if (g_resident_data_base != 0)
        return simple_page_update(g_resident_data_base + 0x3C440, value);
    return 0;
}

extern void two_toggle_b_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_two_toggle_b_draw(void) {
    if (g_resident_data_base != 0)
        two_toggle_b_draw(g_resident_data_base + 0x3CDB0);
}

extern int two_toggle_b_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_two_toggle_b_update(int value) {
    if (g_resident_data_base != 0)
        return two_toggle_b_update(g_resident_data_base + 0x3CDB0, value);
    return 0;
}

extern int UpdateFourOptionMenuInput(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_update_four_option_menu_input(int value) {
    if (g_resident_data_base != 0)
        return UpdateFourOptionMenuInput(g_resident_data_base + 0x3D060, value);
    return 0;
}

extern void four_option_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_four_option_menu_draw(void) {
    if (g_resident_data_base != 0)
        four_option_menu_draw(g_resident_data_base + 0x3D060);
}

extern int two_toggle_a_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_two_toggle_a_update(int value) {
    if (g_resident_data_base != 0)
        return two_toggle_a_update(g_resident_data_base + 0x3D310, value);
    return 0;
}

extern void two_toggle_a_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_two_toggle_a_draw(void) {
    if (g_resident_data_base != 0)
        two_toggle_a_draw(g_resident_data_base + 0x3D310);
}

extern int single_toggle_a_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_single_toggle_a_update(int value) {
    if (g_resident_data_base != 0)
        return single_toggle_a_update(g_resident_data_base + 0x3D900, value);
    return 0;
}

extern void single_toggle_a_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_single_toggle_a_draw(void) {
    if (g_resident_data_base != 0)
        single_toggle_a_draw(g_resident_data_base + 0x3D900);
}

extern int screen_adjust_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_screen_adjust_menu_update(int value) {
    if (g_resident_data_base != 0)
        return screen_adjust_menu_update(g_resident_data_base + 0x3DBB0, value);
    return 0;
}

extern void onoff_menu_draw_with_help(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_onoff_menu_draw_with_help(void) {
    if (g_resident_data_base != 0)
        onoff_menu_draw_with_help(g_resident_data_base + 0x3DBB0);
}

extern int onoff_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_onoff_menu_update(int value) {
    if (g_resident_data_base != 0)
        return onoff_menu_update(g_resident_data_base + 0x3DE60, value);
    return 0;
}

extern void onoff_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_onoff_menu_draw(void) {
    if (g_resident_data_base != 0)
        onoff_menu_draw(g_resident_data_base + 0x3DE60);
}

extern int list_page_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_page_update(int value) {
    if (g_resident_data_base != 0)
        return list_page_update(g_resident_data_base + 0x3EDB8, value);
    return 0;
}

extern void list_page_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_list_page_draw(void) {
    if (g_resident_data_base != 0)
        list_page_draw(g_resident_data_base + 0x3EDB8);
}

extern int audio_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_audio_menu_update(int value) {
    if (g_resident_data_base != 0)
        return audio_menu_update(g_resident_data_base + 0x3D5C0, value);
    return 0;
}

extern void audio_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_audio_menu_draw(void) {
    if (g_resident_data_base != 0)
        audio_menu_draw(g_resident_data_base + 0x3D5C0);
}

extern int single_toggle_c_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_single_toggle_c_update(int value) {
    if (g_resident_data_base != 0)
        return single_toggle_c_update(g_resident_data_base + 0x3E5A8, value);
    return 0;
}

extern void single_toggle_c_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_single_toggle_c_draw(void) {
    if (g_resident_data_base != 0)
        single_toggle_c_draw(g_resident_data_base + 0x3E5A8);
}

extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_update_alt(int value) {
    if (g_resident_data_base != 0)
        return list_menu_update(g_resident_data_base + 0x3E1D8, value);
    return 0;
}

extern void menu_draw_if_active(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_draw_if_active_alt(void) {
    if (g_resident_data_base != 0)
        menu_draw_if_active(g_resident_data_base + 0x3E1D8);
}

extern int list_menu_set_selection(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_set_selection_alt(int value) {
    if (g_resident_data_base != 0)
        return list_menu_set_selection(g_resident_data_base + 0x3E430, value);
    return 0;
}

extern void small_list_menu_draw_rows(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_small_list_menu_draw_rows_alt(void) {
    if (g_resident_data_base != 0)
        small_list_menu_draw_rows(g_resident_data_base + 0x3E430);
}


extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter(void) {
    if (g_resident_data_base != 0)
        UpdateBoltCounter();
}

extern void DrawBoltCounterDeltas(void);

/* Draws the bolt gain and loss numbers, if the menu system exists. */
void resident_draw_bolt_counter_deltas(void) {
    if (g_resident_data_base != 0)
        DrawBoltCounterDeltas();
}

extern void menu_set_screen_field_2bc(void *, int);

/* Gives a value to a menu panel, if the menu system exists. */
void resident_menu_set_screen_field_2bc(int value) {
    if (g_resident_data_base != 0)
        menu_set_screen_field_2bc(g_resident_data_base + 0x376C8, value);
}

extern int menu_update_eight_item_rows(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_menu_update_eight_item_rows(int value) {
    if (g_resident_data_base != 0)
        return menu_update_eight_item_rows(g_resident_data_base + 0x3A388, value);
    return 0;
}

extern void radial_menu_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_radial_menu_draw_alt(void) {
    if (g_resident_data_base != 0)
        radial_menu_draw(g_resident_data_base + 0x3A388);
}

extern void msg_box_init_localized(void *, int, int, int);
/* Passes three values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_localized(int first, int second, int third) { if (g_resident_data_base != 0) msg_box_init_localized(g_resident_data_base + 0x36F28, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt(int first, int second) {
    if (g_resident_data_base != 0)
        msg_box_init_short(g_resident_data_base + 0x36F28, first, second);
}

extern void msg_box_init_long(void *, int, int);

/* Passes two other values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_long(int first, int second) {
    if (g_resident_data_base != 0)
        msg_box_init_long(g_resident_data_base + 0x36F28, first, second);
}

/* Does nothing. */
void menu_no_op_b(void) {
}

extern int g_is_pal_video[] __attribute__((sda));
extern void gfx_set_scale_mode_values(int);

/* Tells the menu code whether a stored game flag is set. */
void menu_apply_pal_scale_mode(void) {
    gfx_set_scale_mode_values(g_is_pal_video[0] != 0);
}

/* func_0029CD48 is in 0029CD48.c. */

/* If the menu system exists and the game is not paused, turns something on and runs a follow-up setup step. */
void menu_start_notice_if_unpaused(void)
{
    extern int g_notice_owner;
    extern int hud_update_record_timers(int);
    extern void level_run_callbacks(void);
    if (g_resident_data_base != 0) {
        if (g_notice_owner == 0) {
            hud_update_record_timers(1);
            level_run_callbacks();
        }
    }
}




extern void menu_draw_with_prompts(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_draw_with_prompts_alt(void) {
    if (g_resident_data_base != 0)
        menu_draw_with_prompts(g_resident_data_base + 0x3CAA8);
}

extern int popup_update_position(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_popup_update_position_alt(int value) {
    if (g_resident_data_base != 0)
        return popup_update_position(g_resident_data_base + 0x3CAA8, value);
    return 0;
}

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C210. */
ASM_FUNC("asm/game", func_0029CF58);

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C230. */
ASM_FUNC("asm/game", func_0029CF78);

/* Original assembly: $at as a working register and trapping addi/add/sub; the compiler cannot emit them. */
ASM_FUNC("asm/game", func_0029CFB0);

ASM_FUNC("asm/game", func_0029D050);

/* Original assembly: $at as a working register and trapping addi/add; the compiler cannot emit them. */
ASM_FUNC("asm/game", func_0029D0E0);

/* Original assembly: lqc2/qmtc2/qmfc2 VU0 ops, $at as a working register and trapping addi/add. */
ASM_FUNC("asm/game", func_0029D258);

/* Original assembly: lqc2/qmtc2/qmfc2 VU0 ops, $at as a working register and trapping addi/add. */
ASM_FUNC("asm/game", func_0029D398);

ASM_FUNC("asm/game", func_0029D4D0);

ASM_FUNC("asm/game", func_0029D7A0);

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C758 (live-in $v1, unconditional `teq` traps; one more nop before the final return). */
ASM_FUNC("asm/game", func_0029D7C0);


extern void *g_progress_condition_jumps[];
extern unsigned char g_map_visited_flags[];
extern unsigned char g_item_owned_flags[];
extern unsigned char g_help_unlocked_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned int g_request_flag_table[];
extern unsigned char g_level_progress_flags[];
extern int g_selected_map_index[];
extern int save_test_flag_bit_2(int, int);

typedef struct { int first, second, third, fourth; } ProgressBand;
extern ProgressBand g_map_marker_table[];

/* Progress-condition dispatcher. The retail dispatch reads the code-address table it
   already has at D_0026CA90 (twelve entries, one per condition) and jumps through it;
   `cases` only keeps the labels alive. The bodies are laid out in the retail's order,
   which puts the ninth condition's bit test before the eighth one's table lookup. */
/* Checks one kind of progress condition (a flag, a counter, a bit, or a callback) and returns whether it is true. */
int progress_condition_met(short kind, int arg)
{
    static void *cases[12] = {&&always_true, &&map_visited, &&item_owned, &&help_unlocked, &&marker_set, &&marker_at_least_two, &&game_flag, &&call_function, &&request_bit, &&level_progress, &&save_bit, &&not_met};
    int kindIndex = kind;

    if ((unsigned)kindIndex >= 12)
        goto not_met;
    goto *g_progress_condition_jumps[kindIndex];
always_true:
    return 1;
map_visited:
    return g_map_visited_flags[arg] != 0;
item_owned:
    return g_item_owned_flags[arg] != 0;
help_unlocked:
    return g_help_unlocked_flags[arg] != 0;
marker_set:
    if (arg < 0x72)
        return g_map_marker_table[arg].fourth != 0;
    goto not_met;
marker_at_least_two:
    if (arg < 0x72)
        return g_map_marker_table[arg].fourth >= 2;
    goto not_met;
game_flag:
    return g_game_flag_table[arg] != 0;
call_function:
    return ((int (*)(void))arg)() != 0;
request_bit: {
    unsigned int mask = 1u << (arg & 0x1F);
    return (g_request_flag_table[(unsigned)arg >> 2] & mask) != 0;
}
level_progress:
    return g_level_progress_flags[(arg & 0xFFFF) + (arg >> 16) * 4] != 0;
save_bit:
    return save_test_flag_bit_2(g_selected_map_index[0], arg);
not_met:
    return 0;
}



/* func_0029DC90 is in 0029DC90.c. */

extern int g_subtitle_pending_word[];
extern unsigned char g_menu_status_flag[];

/* Returns 1 when a progress counter is negative and its flag is set, otherwise 0. */
int menu_test_negative_subtitle_pending(void) {
    if (g_subtitle_pending_word[0] < 0) {
        if (g_menu_status_flag[0] != 0)
            return 1;
    }
    return 0;
}

/* func_0029DD30 is in 0029DD30.c. */

/* func_0029DDC0 is in 0029DDC0.c. */
