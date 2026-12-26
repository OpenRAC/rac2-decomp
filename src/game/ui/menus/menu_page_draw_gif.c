#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls func_0027C540(0)
 *   - Calls func_0029C138()
 *   - Calls func_0027C660()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

extern void DoGifPaging(void);

void SetupGifPaging(long);

void DoGifPaging(void);

/* 
 * Function: func_002D2EE0
 * 
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls func_0027C540(0) (with zero argument)
 * - Calls func_0029C7A0()
 * - Calls func_0027C660()
 * - Restores return address
 * - Returns 0
 *
 * Notes:
 * - The function follows standard MIPS ABI prologue/epilogue.
 * - Delay slots are filled with NOP or argument setup as seen in disassembly.
 * - No local variables used.
 * - All external function addresses come from the assigned externals list.
 */

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

extern void resident_popup_draw_alt(void);

/* Draws a menu page between the start and end of screen drawing. */
long long card_prompts_draw(void)
{
    SetupGifPaging(0);
    resident_popup_draw_alt();
    DoGifPaging();
    return 0;
}

/* func_002D5570 is matched in 002D5540-g8.c (-G8 small data). */

/* Does nothing and returns zero. */
int card_prompts_leave(void) {
    return 0;
}

/* func_002D55E0 uses small data in 002D5540-g8.c. */

extern void resident_small_list_menu_draw_rows_alt(void);

/* Draws a second kind of menu page between the start and end of screen drawing. */
int title_page_draw(void) {
    SetupGifPaging(0);
    resident_small_list_menu_draw_rows_alt();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern void menu_set_value(char *, int);
extern void small_list_menu_set_rows(char *, char *);
extern char g_title_rows[];

/* Sets up the text of a menu page when the menu data is loaded. */
int title_page_enter(void)
{
    if (g_ui[0] != 0) {
        menu_set_value(&g_ui[0]->small_list_menu, 1);
        small_list_menu_set_rows(&g_ui[0]->small_list_menu, g_title_rows);
    }
    return 0;
}

extern PadState g_pad_state;
extern MenuSystem g_menu_system;
extern int resident_list_menu_update_alt(int);
extern int list_menu_get_selected_record(unsigned char *);
extern void menu_start_action(int);

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_options_page_update(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_list_menu_update_alt(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_ui[0]) {
            char *entry = (char *)list_menu_get_selected_record(&g_ui[0]->list_menu);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 12);
            menu_start_action((int)&request);
        }
    }
    return result;
}


extern void resident_menu_draw_if_active_alt(void);

/* Draws a third kind of menu page between the start and end of screen drawing. */
int title_options_page_draw(void) {
    SetupGifPaging(0);
    resident_menu_draw_if_active_alt();
    DoGifPaging();
    return 0;
}

extern void list_menu_set_enabled(char *, int);
extern void list_menu_set_record_table(char *, char *);
extern char g_title_options_rows[];

/* Sets up the text of another menu page when the menu data is loaded. */
int title_options_page_enter(void)
{
    if (g_ui[0] != 0) {
        list_menu_set_enabled(&g_ui[0]->list_menu, 1);
        list_menu_set_record_table(&g_ui[0]->list_menu, g_title_options_rows);
    }
    return 0;
}

extern int g_menu_input_flags;
extern int resident_map_screen_update_layout(int);

/* Draws a menu page using the current button state. */
int planets_map_update(void) {
    resident_map_screen_update_layout(g_menu_input_flags);
    return 0;
}

extern void resident_map_screen_draw(void);

/* Draws a fourth kind of menu page between the start and end of screen drawing. */
int planets_map_draw(void) {
    SetupGifPaging(0);
    resident_map_screen_draw();
    DoGifPaging();
    return 0;
}

extern int g_menu_choice;

/* Clears the saved menu choice to "none". */
int planets_map_enter(void) {
    g_menu_choice = -1;
    return 0;
}

/* Does nothing and returns zero. */
int planets_map_leave(void) {
    return 0;
}

extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern int g_map_overlay_state[];
extern void FadeToBlack(int);
extern void menu_set_pause_scale_inverse(float);
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int stub_empty_23(void);
extern int stub_empty_24(void);
extern void data_set_small_value_and_refresh(int, int);
extern int request_begin_slot(int, int, int, int, int);
extern int resident_planet_screen_update(int);

/* Reads the buttons on the page-select menu: cancel closes, confirm picks the highlighted page and plays a sound or starts the change. */
int planet_info_update(void)
{
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        FadeToBlack(4);
        menu_set_pause_scale_inverse(4.0f);
        result = menu_go_back();
    } else if (flags & 0xD00) {
        result = 1;
        g_selected_map_index = g_current_map_index;
    } else if (flags & 0x40) {
        int *base = g_map_overlay_state;
        if (g_current_map_index != base[0x230 / 4]) {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            if (base[0x230 / 4] != 0 && g_mission_active_flag == 0 && base[0x230 / 4] == 2) {
                request_begin_slot(6, 2, 1, 0x19, 0);
            } else if (stub_empty_23() && stub_empty_24()) {
                data_set_small_value_and_refresh(g_map_overlay_state[0x230 / 4], 1);
            } else {
                request_begin_slot(6, 2, 1, g_map_overlay_state[0x230 / 4], 0);
            }
        } else {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            FadeToBlack(4);
        }
    } else {
        resident_planet_screen_update(flags);
    }
finish:
    return result;
}

extern void resident_planet_screen_draw(void);

/* Draws a fifth kind of menu page between the start and end of screen drawing. */
int planet_info_draw(void) {
    SetupGifPaging(0);
    resident_planet_screen_draw();
    DoGifPaging();
    return 0;
}

extern int menu_process_request(int, int, int *);

/* Sends a menu request and ignores the result. */
int menu_send_request(int first, int second) {
    int result[4];
    result[0] = 0;
    return menu_process_request(first, second, result);
}

extern int g_save_menu_flags __attribute__((sda));
extern char g_language __attribute__((sda));
extern int g_map_targets[];
extern int g_message_panel_flags;
extern void *g_menu_request_jump_table[];
extern void menu_clear_confirm_pending(void);
extern void settings_store_four(int, int, int, int);
extern void menu_set_size_limits(int, int);
extern void snd_play_menu_sound_if_enabled(int, int);

/* Handles a request by type (0 and 1 do nothing): the others set a state code and its parameters in
   the block at D_001F2840, change the flags of D_001A7424 or call the helpers. Types 6 to 11 store 0
   through `result` and return 1 (type 7 falls through into type 8). The dispatch reads the table
   retail already has at D_0026CD60 (fourteen code addresses, one per type; types 0 and 1 go to the
   common return); `cases` only keeps the labels alive. */
int menu_process_request(int type, int value, int *result)
{
    static void *cases[12] = {&&set_next_page, &&request_with_panel_off, &&request_with_panel_on, &&enter_state_5, &&enter_state_3, &&enter_state_4, &&enter_state_6, &&enter_state_7, &&set_language, &&play_sound, &&clear_settings_and_request, &&request_type_11};
    int ret = 0;

    if ((unsigned)type >= 14)
        goto done;
    goto *g_menu_request_jump_table[type];
set_next_page:
    g_menu_system.next = value;
    goto done;
request_with_panel_off:
    snd_play_from_global_bank(4, 0, 0);
    menu_clear_confirm_pending();
    g_save_menu_flags = (g_save_menu_flags | 2) & ~4;
    g_message_panel_flags = 0;
    request_begin_slot(4, 1, 1, value, 0);
    goto done;
request_with_panel_on:
    snd_play_from_global_bank(4, 0, 0);
    g_save_menu_flags = (g_save_menu_flags | 4) & ~2;
    request_begin_slot(4, 1, 1, value, 0);
    g_message_panel_flags = 1;
    goto done;
enter_state_5: {
    MenuSystem *root;
    int index = value >> 16;
    if (index != 0) {
        MenuSystem *first = &g_menu_system;
        first->scene_moby = g_map_targets[index];
    }
    root = &g_menu_system;
    root->return_page = root->current;
    root->return_kind = root->opened_as;
    root->close_request = MENU_CLOSE_SCENE;
    root->action_value = value & 0xFFFF;
    ret = 1;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
    goto done;
}
enter_state_3: {
    MenuSystem *root = &g_menu_system;
    root->action_value = value;
    root->return_page = root->current;
    root->close_request = MENU_CLOSE_MOVIE;
    root->return_kind = root->opened_as;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
}
enter_state_4: {
    MenuSystem *root = &g_menu_system;
    root->return_page = root->current;
    root->return_kind = root->opened_as;
    root->close_request = MENU_CLOSE_MOVIE_IN_LANGUAGE;
    root->action_value = value;
    ret = 1;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
    goto done;
}
enter_state_6: {
    MenuSystem *root = &g_menu_system;
    root->return_page = root->current;
    root->return_kind = root->opened_as;
    root->close_request = MENU_CLOSE_MOVIE_LANGUAGE_0;
    root->action_value = value;
    ret = 1;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
    goto done;
}
enter_state_7: {
    MenuSystem *root = &g_menu_system;
    root->return_page = root->current;
    root->return_kind = root->opened_as;
    root->close_request = 7;
    ret = 1;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
    goto done;
}
set_language:
    g_language = value;
    ret = 1;
    *result = 0;
    goto done;
play_sound:
    snd_play_menu_sound_if_enabled(2, 0x11);
    goto done;
clear_settings_and_request:
    snd_play_from_global_bank(4, 0, 0);
    settings_store_four(0, 0, 0, 0);
    menu_set_size_limits(0, 0);
    request_begin_slot(4, 1, 9, (int)g_menu_system.current, 0);
    goto done;
request_type_11:
    request_begin_slot(4, 1, 11, (int)g_menu_system.current, 0);
done:
    return ret;
}

/* Runs the request for the currently highlighted row of a menu. */
int menu_process_selected_row_request(char *object, int arg, int *result)
{
    typedef struct { int first, value, third; } Row;
    Row *rows = *(Row **)(object + 0x34);
    int index = *(int *)(object + 0x40);
    return menu_process_request(arg, rows[index].value, result);
}

/* Runs the request stored in one menu entry. */
int menu_process_entry_request(char *object, int *result) {
    return menu_process_request(*(short *)(object + 2), *(int *)(object + 4), result);
}
