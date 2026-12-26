#include "common.h"
#include "structs/ui.h"

extern int g_menu_level_choice;

/* Sets a stored level choice to -1, meaning nothing is selected. */
void menu_clear_level_choice(void)
{
    g_menu_level_choice = -1;
}

/* func_0029BCD8 is in 0029BCC8-g8.c. */

extern UiState *g_ui;
extern void hud_update_subobject_alt(void *);

/* Draws the first on-screen menu panel, if the menu system exists. */
void resident_hud_update_subobject_alt(void) {
    if (g_ui != 0)
        hud_update_subobject_alt(&g_ui->hud);
}

extern int g_mission_menu_depth __attribute__((sda));
extern int g_mission_select_enabled __attribute__((sda));
extern int g_notice_owner;
extern void circle_menu_draw(void *);

/* Draws a menu panel, but only when the menu system exists and the game is in the right state. */
void resident_circle_menu_draw(void) {
    if (g_mission_menu_depth != 0 && g_notice_owner == 0 && g_mission_select_enabled != 0 && g_ui != 0)
        circle_menu_draw(&g_ui->circle_menu);
}

/* func_0029BF08 is in 0029BCC8-g8.c. */

/* Does nothing. */
void menu_no_op_a(void) {
}

extern void hud_update_subsystems(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_hud_update_subsystems(void) {
    if (g_ui != 0)
        hud_update_subsystems(&g_ui->hud);
}

extern void hud_item_bolt_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_hud_item_bolt_draw(void) {
    if (g_ui != 0)
        hud_item_bolt_draw(&g_ui->hud);
}

extern void choice_list_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_choice_list_draw(void) {
    if (g_ui != 0)
        choice_list_draw(&g_ui->choice_list);
}

extern int choice_list_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_choice_list_update(int value) {
    if (g_ui != 0)
        return choice_list_update(&g_ui->choice_list, value);
    return 0;
}

extern void weapon_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_weapon_screen_draw(void) {
    if (g_ui != 0)
        weapon_screen_draw(&g_ui->weapon_screen);
}

extern void gadget_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_gadget_screen_draw(void) {
    if (g_ui != 0)
        gadget_screen_draw(&g_ui->gadget_screen);
}

extern int weapon_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_weapon_screen_update(int value) {
    if (g_ui != 0)
        return weapon_screen_update(&g_ui->weapon_screen, value);
    return 0;
}

extern int gadget_screen_update(void *, int, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_gadget_screen_update(int first, int second)
{
    if (g_ui != 0)
        return gadget_screen_update(&g_ui->gadget_screen, first, second);
    return 0;
}

extern int mission_screen_place_parts(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_mission_screen_place_parts(int value) {
    if (g_ui != 0)
        return mission_screen_place_parts(&g_ui->mission_screen, value);
    return 0;
}

extern void mission_screen_draw_parts(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_mission_screen_draw_parts(void) {
    if (g_ui != 0)
        mission_screen_draw_parts(&g_ui->mission_screen);
}

extern int list_screen_layout(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_screen_layout(int value) {
    if (g_ui != 0)
        return list_screen_layout(&g_ui->list_screen, value);
    return 0;
}

extern void list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_list_screen_draw(void) {
    if (g_ui != 0)
        list_screen_draw(&g_ui->list_screen);
}

extern void map_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_map_screen_draw(void) {
    if (g_ui != 0)
        map_screen_draw(&g_ui->map_screen);
}

extern int map_screen_update_layout(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_map_screen_update_layout(int value) {
    if (g_ui != 0)
        return map_screen_update_layout(&g_ui->map_screen, value);
    return 0;
}

extern void planet_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_planet_screen_draw(void) {
    if (g_ui != 0)
        planet_screen_draw(&g_ui->planet_screen);
}

extern int planet_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_planet_screen_update(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}

extern void item_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_item_screen_draw(void) {
    if (g_ui != 0)
        item_screen_draw(&g_ui->item_screen);
}

extern int item_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_item_screen_update(int value) {
    if (g_ui != 0)
        return item_screen_update(&g_ui->item_screen, value);
    return 0;
}

extern void tab_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_tab_screen_draw(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

extern int tab_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_tab_screen_update(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

/* Same as the other 3BE08 panel draw: draws the menu panel if the menu system exists. */
void resident_tab_screen_draw_alt(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

/* Same as the other 3BE08 panel update: updates the menu panel and returns its answer. */
int resident_tab_screen_update_alt(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

extern void item_list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_item_list_screen_draw(void) {
    if (g_ui != 0)
        item_list_screen_draw(&g_ui->item_list_screen);
}

extern int item_list_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_item_list_screen_update(int value) {
    if (g_ui != 0)
        return item_list_screen_update(&g_ui->item_list_screen, value);
    return 0;
}

extern void help_log_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_help_log_screen_draw(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}

extern int help_log_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_help_log_screen_update(int value) {
    if (g_ui != 0)
        return help_log_screen_update(&g_ui->help_log_screen, value);
    return 0;
}

extern void controls_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_controls_screen_draw(void) {
    if (g_ui != 0)
        controls_screen_draw(&g_ui->controls_screen);
}

extern int controls_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_controls_screen_update(int value) {
    if (g_ui != 0)
        return controls_screen_update(&g_ui->controls_screen, value);
    return 0;
}

extern int UpdateFourOptionMenuInput(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_update_camera_screen_input(int value) {
    if (g_ui != 0)
        return UpdateFourOptionMenuInput(&g_ui->camera_screen, value);
    return 0;
}

extern void camera_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_camera_screen_draw(void) {
    if (g_ui != 0)
        camera_screen_draw(&g_ui->camera_screen);
}

extern int helpdesk_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_helpdesk_screen_update(int value) {
    if (g_ui != 0)
        return helpdesk_screen_update(&g_ui->helpdesk_screen, value);
    return 0;
}

extern void helpdesk_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_helpdesk_screen_draw(void) {
    if (g_ui != 0)
        helpdesk_screen_draw(&g_ui->helpdesk_screen);
}

extern int subtitles_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_subtitles_screen_update(int value) {
    if (g_ui != 0)
        return subtitles_screen_update(&g_ui->subtitles_screen, value);
    return 0;
}

extern void subtitles_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_subtitles_screen_draw(void) {
    if (g_ui != 0)
        subtitles_screen_draw(&g_ui->subtitles_screen);
}

extern int progressive_scan_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_progressive_scan_screen_update(int value) {
    if (g_ui != 0)
        return progressive_scan_screen_update(&g_ui->progressive_scan_screen, value);
    return 0;
}

extern void progressive_scan_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_progressive_scan_screen_draw(void) {
    if (g_ui != 0)
        progressive_scan_screen_draw(&g_ui->progressive_scan_screen);
}

extern int widescreen_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_widescreen_screen_update(int value) {
    if (g_ui != 0)
        return widescreen_screen_update(&g_ui->widescreen_screen, value);
    return 0;
}

extern void widescreen_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_widescreen_screen_draw(void) {
    if (g_ui != 0)
        widescreen_screen_draw(&g_ui->widescreen_screen);
}

extern int list_page_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_page_update(int value) {
    if (g_ui != 0)
        return list_page_update(&g_ui->list_page, value);
    return 0;
}

extern void list_page_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_list_page_draw(void) {
    if (g_ui != 0)
        list_page_draw(&g_ui->list_page);
}

extern int sound_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_sound_screen_update(int value) {
    if (g_ui != 0)
        return sound_screen_update(&g_ui->sound_screen, value);
    return 0;
}

extern void sound_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_sound_screen_draw(void) {
    if (g_ui != 0)
        sound_screen_draw(&g_ui->sound_screen);
}

extern int vibration_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_vibration_screen_update(int value) {
    if (g_ui != 0)
        return vibration_screen_update(&g_ui->vibration_screen, value);
    return 0;
}

extern void vibration_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_vibration_screen_draw(void) {
    if (g_ui != 0)
        vibration_screen_draw(&g_ui->vibration_screen);
}

extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_update_alt(int value) {
    if (g_ui != 0)
        return list_menu_update(&g_ui->list_menu, value);
    return 0;
}

extern void menu_draw_if_active(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_draw_if_active_alt(void) {
    if (g_ui != 0)
        menu_draw_if_active(&g_ui->list_menu);
}

extern int small_list_menu_set_selected(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_set_selection_alt(int value) {
    if (g_ui != 0)
        return small_list_menu_set_selected(&g_ui->small_list_menu, value);
    return 0;
}

extern void small_list_menu_draw_rows(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_small_list_menu_draw_rows_alt(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}


extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter(void) {
    if (g_ui != 0)
        UpdateBoltCounter();
}

extern void DrawBoltCounterDeltas(void);

/* Draws the bolt gain and loss numbers, if the menu system exists. */
void resident_draw_bolt_counter_deltas(void) {
    if (g_ui != 0)
        DrawBoltCounterDeltas();
}

extern void hud_set_bolt_counter(void *, int);

/* Gives a value to a menu panel, if the menu system exists. */
void resident_hud_set_bolt_counter(int value) {
    if (g_ui != 0)
        hud_set_bolt_counter(&g_ui->hud.hud, value);
}

extern int quick_select_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_quick_select_screen_update(int value) {
    if (g_ui != 0)
        return quick_select_screen_update(&g_ui->quick_select_screen, value);
    return 0;
}

extern void quick_select_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_quick_select_screen_draw_alt(void) {
    if (g_ui != 0)
        quick_select_screen_draw(&g_ui->quick_select_screen);
}

extern void msg_box_init_localized(void *, int, int, int);
/* Passes three values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_localized(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized(&g_ui->hud, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt(int first, int second) {
    if (g_ui != 0)
        msg_box_init_short(&g_ui->hud, first, second);
}

extern void msg_box_init_long(void *, int, int);

/* Passes two other values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_long(int first, int second) {
    if (g_ui != 0)
        msg_box_init_long(&g_ui->hud, first, second);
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
    if (g_ui != 0) {
        if (g_notice_owner == 0) {
            hud_update_record_timers(1);
            level_run_callbacks();
        }
    }
}




extern void popup_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_popup_draw_alt(void) {
    if (g_ui != 0)
        popup_draw(&g_ui->popup);
}

extern int popup_update_position(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_popup_update_position_alt(int value) {
    if (g_ui != 0)
        return popup_update_position(&g_ui->popup, value);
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
