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

extern void resident_list_page_draw(void);

extern char F7cb419c1_D_001F2840[];

extern int F7cb419c1_FUN_002DE618(int arg);

/* Candidate function: FUN_002d3390 */
/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
unsigned long long old_options_page_draw(void)
{
    SetupGifPaging(0);
    resident_list_page_draw();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern float g_resident_list_page_records[];
extern void ref_L00_002D33C0_01(unsigned char *, float *);

/* Sets up the model preview helper object for the menu if the menu is open. */
int old_options_page_enter(void)
{
    if (g_ui[0] != 0)
        ref_L00_002D33C0_01(&g_ui[0]->list_page, g_resident_list_page_records);
    return 0;
}



extern PadState g_pad_state;
extern MenuSystem g_menu_system;
extern int resident_item_list_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the current message to the page handler. */
int item_help_page_update(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_item_list_screen_update((int)g_pad_state.held_unmasked);
    return result;
}

extern void resident_item_list_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int item_help_page_draw(void) {
    SetupGifPaging(0);
    resident_item_list_screen_draw();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern void item_list_screen_set_title_mode(char *, int);
extern void item_list_screen_fill(char *, char *);
extern void item_list_screen_reset(char *);
extern void item_list_screen_set_extra_value(char *, char *);
extern char g_menu_item_table_first[];
extern char g_preview_extra_value_first[];

/* Sets up the first model preview object of the menu with its model data. */
int weapon_help_page_enter(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode(&g_ui[0]->item_list_screen, 0);
        item_list_screen_fill(&g_ui[0]->item_list_screen, g_menu_item_table_first);
        item_list_screen_reset(&g_ui[0]->item_list_screen);
        item_list_screen_set_extra_value(&g_ui[0]->item_list_screen, g_preview_extra_value_first);
    }
    return 0;
}

extern char g_menu_item_table_second[];
extern char g_preview_extra_value_second[];

/* Sets up the second model preview object of the menu with its model data. */
int gadget_help_page_enter(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode(&g_ui[0]->item_list_screen, 1);
        item_list_screen_fill(&g_ui[0]->item_list_screen, g_menu_item_table_second);
        item_list_screen_reset(&g_ui[0]->item_list_screen);
        item_list_screen_set_extra_value(&g_ui[0]->item_list_screen, g_preview_extra_value_second);
    }
    return 0;
}



/* func_002D36A0 is in its -G8 sibling. */

extern int GetIconFrame(int, int);
extern double __extendsfdf2(float);
extern int __cmpdf2(double, double);
extern double __subdf3(double, double);
extern double __muldf3(double, double);
extern int __fixdfsi(double);
extern void hud_draw_sprite_gradient(int, int, int, int, int, int *);
typedef struct {
    int value, displayChoice, selectionMask, requiredBits, icon;
} PreviewChoice;
extern PreviewChoice g_preview_choices[];
extern int g_hud_mode[] __attribute__((sda));
extern float g_hud_scale[] __attribute__((sda));
/* A screen coordinate scaled for the display; mode 1 also takes an offset in unscaled pixels. */
static __inline__ int scaled_screen_coord(int mode, float value, float offset)
{
    float scaled = value * g_hud_scale[0] + 0.5f;
    if (mode == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}
/* A size scaled for the display; any mode but 0 also takes a whole-pixel adjustment. */
static __inline__ int scaled_screen_size(int mode, float value, int adjust)
{
    if (mode != 0)
        return (int)(value * g_hud_scale[0] + 0.5f) + adjust;
    return (int)(value * g_hud_scale[0] + 0.5f);
}

/* Draws the icon of preview choice `index` at column `x`, fading its left and right edges by their
   distance from the middle of the 512-wide screen. */
void DrawPreviewChoiceIcon(int index, int x)
{
    int colors[4];
    int leftAlpha;
    int rightAlpha;
    int right;
    int texture;
    int y;
    int height;
    int left = x + 2;
    int baseColor = 0xf0f0b0;
    double distance;
    int mode;

    texture = GetIconFrame(0xea97, g_preview_choices[index].icon);
    distance = __extendsfdf2(256.0f - (float)left);
    if (__cmpdf2(distance, 0.0) < 0)
        distance = __subdf3(0.0, distance);
    leftAlpha = 128 - __fixdfsi(__muldf3(distance, 0.75));
    distance = __extendsfdf2(256.0f - (float)(x + 40));
    if (__cmpdf2(distance, 0.0) < 0)
        distance = __subdf3(0.0, distance);
    rightAlpha = 128 - __fixdfsi(__muldf3(distance, 0.75));
    if (leftAlpha < 0)
        leftAlpha = 0;
    if (rightAlpha < 0)
        right = 0;
    else
        right = rightAlpha;
    leftAlpha <<= 24;
    right <<= 24;
    colors[2] = colors[0] = leftAlpha | baseColor;
    colors[3] = colors[1] = right | baseColor;
    mode = g_hud_mode[0];
    y = scaled_screen_coord(mode, 334.0f, 4.0f);
    height = scaled_screen_size(mode, 40.0f, 0);
    hud_draw_sprite_gradient(texture, left, y, 40, height, colors);
}

/* func_002D3FA0 is defined in 002D3FA0-options-g8.c. */

/* func_002D4948 is defined in 002D4948-options-g8.c. */

/* Updates the saved choice number in the menu state using a helper. */
int ship_page_leave(void)
{
    char *p = F7cb419c1_D_001F2840;

    *(int *)(p + 0x1CC) = F7cb419c1_FUN_002DE618(*(int *)(p + 0x1CC));
    return 0;
}

/* func_002D4E48 is in the -G8 sibling. */


extern int g_menu_choice_counter;

/* Clears the menu counter back to zero. */
int moves_list_enter(void) {
    g_menu_choice_counter = 0;
    return 0;
}



extern UiState *g_ui[] __attribute__((sda));
extern void *tab_screen_get_selected_value(void *);

/* Stores the preview object of the open menu into the given menu item. */
int options_page_text_update(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}

/* func_002D52D8 is in the -G8 sibling. */

/* func_002D53F0 is defined in 002D53F0.c. */

extern void menu_clear_counter(void);
extern void tab_screen_set_tables(char *, char *, char *, char *);
extern void tab_screen_switch_tab(char *, int);
extern char g_help_rows[], g_options_rows[], g_special_rows[];

/* Sets up the preview object of the open menu with its data tables and turns it on. */
int options_page_enter(void)
{
    menu_clear_counter();
    if (g_ui[0] != 0) {
        tab_screen_set_tables(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab(&g_ui[0]->tab_screen, 1);
    }
    return 0;
}

extern int g_menu_input_flags;
extern int resident_popup_update_position_alt(int);

/* Runs the common menu button handling with the current pressed buttons. */
int load_prompts_update(void) {
    resident_popup_update_position_alt(g_menu_input_flags);
    return 0;
}

extern int g_menu_input_flags;
extern int resident_popup_update_position_alt(int);

/* Runs the common menu button handling with the current pressed buttons. */
int save_prompts_update(void) {
    resident_popup_update_position_alt(g_menu_input_flags);
    return 0;
}
