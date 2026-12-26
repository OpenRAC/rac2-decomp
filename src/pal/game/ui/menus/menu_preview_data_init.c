#include "include_asm.h"
#include "names.h"
#include "structs/ui_pal.h"
#include "structs/menu.h"

/* func_PAL_002D6058, the PAL copy of func_002D5480: the same C, where the object offset 0x3BE08
   becomes 0x3C210 and the callees are PAL's own. */
extern UiState *g_ui[] __attribute__((sda));
extern void menu_clear_counter(void);
extern void tab_screen_set_tables_pal(char *, char *, char *, char *);
extern void tab_screen_switch_tab_pal(char *, int);
extern char g_help_rows[], g_options_rows[], g_special_rows[];

int options_page_enter_pal(void)
{
    menu_clear_counter();
    if (g_ui[0] != 0) {
        tab_screen_set_tables_pal(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab_pal(&g_ui[0]->tab_screen, 1);
    }
    return 0;
}

/* func_PAL_002D60C8, the PAL copy of func_L00_0034E950: the same C, calling PAL's func_PAL_0029D8A0. */
extern int g_menu_input_flags;
extern int resident_popup_update_position(int);

int planets_map_update_pal(void)
{
    resident_popup_update_position(g_menu_input_flags);
    return 0;
}

extern int g_menu_input_flags;
extern int resident_popup_update_position_alt(int);
extern int g_menu_input_flags;
extern int resident_popup_update_position_alt(int);

/* Passes the current pad buttons to the page button handler (PAL). */
int load_prompts_update_pal(void) {
    resident_popup_update_position_alt(g_menu_input_flags);
    return 0;
}

#include "common.h"
extern void resident_popup_draw(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int planets_map_draw_pal(void)
{
  SetupGifPaging(0);
  resident_popup_draw();
  DoGifPaging();
  return 0;
}


extern void resident_small_list_menu_draw_rows(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int menu_page_draw_list_pal(void)
{
  SetupGifPaging(0);
  resident_small_list_menu_draw_rows();
  DoGifPaging();
  return 0;
}


extern UiState *g_ui[] __attribute__((sda));
extern void menu_set_value(char *, int);
extern void small_list_menu_set_rows_pal(char *, char *);
extern char g_title_rows[];

/* Sets up the first list menu page: enables it and gives it its records (PAL). */
int title_page_enter_pal(void)
{
    if (g_ui[0] != 0) {
        menu_set_value(&g_ui[0]->small_list_menu, 1);
        small_list_menu_set_rows_pal(&g_ui[0]->small_list_menu, g_title_rows);
    }
    return 0;
}


extern void resident_menu_draw_if_active(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int menu_page_draw_list_second_pal(void)
{
  SetupGifPaging(0);
  resident_menu_draw_if_active();
  DoGifPaging();
  return 0;
}


extern void list_menu_set_enabled(char *, int);
extern void list_menu_set_record_table_pal(char *, char *);

extern char g_ui_object_data[];

/* Sets up the second list menu page: enables it and gives it its record table (PAL). */
int title_options_page_enter_pal(void)
{
    if (g_ui[0] != 0) {
        list_menu_set_enabled(&g_ui[0]->list_menu, 1);
        list_menu_set_record_table_pal(&g_ui[0]->list_menu, g_ui_object_data);
    }
    return 0;
}


extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_popup_draw_alt(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
long long card_prompts_draw_pal(void)
{
    SetupGifPaging(0);
    resident_popup_draw_alt();
    DoGifPaging();
    return 0;
}

extern int g_menu_choice;

/* Clears the menu choice to -1 (PAL). */
int planets_map_enter_pal(void) {
    g_menu_choice = -1;
    return 0;
}


extern MenuSystem g_menu_system;
extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern int g_map_overlay_state[];
extern void FadeToBlack(int);
extern void menu_set_pause_scale_inverse(float);
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int stub_empty_24(void);
extern int stub_empty_24(void);
extern void data_set_small_value_and_refresh(int, int);
extern int request_begin_slot(int, int, int, int, int);
extern int menu_update_info_panel_pal(int);
extern int stub_empty_23(void);

/* Handles input on the map page: close, select or move the map target, starting the level load or message when a new target is chosen (PAL). */
int planet_info_update_pal(void)
{
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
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
        menu_update_info_panel_pal(flags);
    }
finish:
    return result;
}


extern void resident_small_list_menu_draw_rows_alt(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int title_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_small_list_menu_draw_rows_alt();
    DoGifPaging();
    return 0;
}

extern int menu_process_request_pal(int, int, int *);

/* Processes a menu request with a throwaway result slot (PAL). */
int menu_send_request_pal(int type, int value) {
    int result[4];
    result[0] = 0;
    return menu_process_request_pal(type, value, result);
}


extern int menu_process_request(int, int, int *);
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
int menu_process_request_pal(int type, int value, int *result)
{
    static void *cases[12] = {&&L3, &&L4, &&L5, &&L6, &&L7, &&L8, &&L10, &&L11, &&L9, &&L2, &&L12, &&L13};
    int ret = 0;

    if ((unsigned)type >= 14)
        goto done;
    goto *g_menu_request_jump_table[type];
L3:
    g_menu_system.next = value;
    goto done;
L4:
    snd_play_from_global_bank(4, 0, 0);
    menu_clear_confirm_pending();
    g_save_menu_flags = (g_save_menu_flags | 2) & ~4;
    g_message_panel_flags = 0;
    request_begin_slot(4, 1, 1, value, 0);
    goto done;
L5:
    snd_play_from_global_bank(4, 0, 0);
    g_save_menu_flags = (g_save_menu_flags | 4) & ~2;
    request_begin_slot(4, 1, 1, value, 0);
    g_message_panel_flags = 1;
    goto done;
L6: {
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
L7: {
    MenuSystem *root = &g_menu_system;
    root->action_value = value;
    root->return_page = root->current;
    root->close_request = MENU_CLOSE_MOVIE;
    root->return_kind = root->opened_as;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
}
L8: {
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
L10: {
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
L11: {
    MenuSystem *root = &g_menu_system;
    root->return_page = root->current;
    root->return_kind = root->opened_as;
    root->close_request = 7;
    ret = 1;
    snd_play_menu_sound_if_enabled(0, 0x11);
    *result = 0;
    goto done;
}
L9:
    g_language = value;
    ret = 1;
    *result = 0;
    goto done;
L2:
    snd_play_menu_sound_if_enabled(2, 0x11);
    goto done;
L12:
    snd_play_from_global_bank(4, 0, 0);
    settings_store_four(0, 0, 0, 0);
    menu_set_size_limits(0, 0);
    request_begin_slot(4, 1, 9, (int)g_menu_system.current, 0);
    goto done;
L13:
    request_begin_slot(4, 1, 11, (int)g_menu_system.current, 0);
done:
    return ret;
}


/* Processes the request stored in the selected row of a menu object (PAL). */
int menu_process_selected_row_request_pal(char *object, int arg, int *result)
{
    typedef struct { int first, value, third; } Row;
    Row *rows = *(Row **)(object + 0x34);
    int index = *(int *)(object + 0x40);
    return menu_process_request_pal(arg, rows[index].value, result);
}


/* Processes the request stored in a menu entry (PAL). */
void menu_process_entry_request_pal(char *object, int *result) {
    menu_process_request_pal(*(short *)(object + 2), *(int *)(object + 4), result);
}


