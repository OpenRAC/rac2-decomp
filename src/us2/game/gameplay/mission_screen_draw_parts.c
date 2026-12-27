#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/map_overlay.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern void label_draw_us2(char *a);

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
void mission_screen_draw_parts_us2(UiMissionScreen *screen)
{
    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw_us2(screen->labels);
    label_draw_us2(&screen->labels[1]);
    label_draw_us2(&screen->labels[2]);
}

char *popup_construct_us2(UiPopup *screen)
{
    prompt_bar_construct(&screen->prompts);
    sprite_construct(&screen->highlight);
    return screen;
}

void popup_set_flag_on_us2(UiPopup *popup) {s32 flagValue=1;popup->flag=flagValue;}

void popup_set_box_value_us2(UiPopup *owner, int value)
{
    prompt_bar_set_texts_enabled(&owner->prompts, value);
}

/* Measured target: byte-identical across all 27 levels. */
void popup_set_row_us2(UiPopup *popup, s32 row) { popup->row = row; }

/* Calls a one-argument helper three times with three fixed small integers, passes the three results and a pointer plus 8 to a four-argument helper, calls a two-argument helper with the same address and 0.0f, then clears the word at offset 764. */
/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden_us2(UiPopup *popup)
{
    int first = GetLocalizedString(TEXT_SAVE_GAME);
    int second = GetLocalizedString(TEXT_SELECT_FILE);

    prompt_bar_set_texts(&popup->prompts, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_spacing(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

extern void prompt_bar_set_texts_us2(void *, void *, void *, void *);
extern void prompt_bar_set_spacing_us2(void *, float);

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_us2(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(TEXT_LOAD_GAME);
    secondText = GetLocalizedString(TEXT_SELECT_FILE);
    thirdText = GetLocalizedString(TEXT_EXIT);

    prompt_bar_set_texts_us2(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing_us2(box, 0.0f);

    popup->unk_2FC = 1;
}

extern int g_menu_prompt_flag_a __attribute__((sda));
extern int g_menu_panel_flag_l00 __attribute__((sda));
extern void prompt_bar_set_extras_enabled_us2(int *p, int flag);
extern void prompt_bar_draw_us2(int *p);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
void popup_draw_us2(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_panel_flag_l00 != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled_us2(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled_us2(&obj->prompts, 1);
    prompt_bar_draw_us2(&obj->prompts);
    sprite_draw(&obj->highlight);
}

extern char *func_L00_0042BAD0_1(char *object);
extern char *func_L00_0042C290_1(char *object);

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
char *list_screen_construct_us2(UiListScreen *object)
{
    func_L00_0042BAD0_1(object->sprites);
    func_L00_0042BAD0_1(&object->sprites[1]);
    func_L00_0042BAD0_1(&object->sprites[2]);
    func_L00_0042BAD0_1(&object->sprites[3]);
    func_L00_0042C290_1(object->labels);
    func_L00_0042C290_1(&object->labels[1]);
    func_L00_0042C290_1(&object->labels[2]);
    func_L00_0042C290_1(&object->labels[3]);
    func_L00_0042C290_1(&object->labels[4]);
    func_L00_0042C290_1(&object->labels[5]);
    func_L00_0042C290_1(&object->labels[6]);
    func_L00_0042C290_1(&object->labels[7]);
    func_L00_0042C290_1(&object->labels[8]);
    return object;
}

/* list_screen_layout_us2, the USA v2.00 copy of list_screen_layout: the same C, where the widgets moved
   and the scale is read from its global at each call instead of a local copy. */

extern Vec2f g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Vec2f g_list_screen_scale __attribute__((sda));
/* Two views of one object: retail reads .x through $gp and .y through its absolute macro form. */
extern Vec2f D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern MapOverlay g_map_overlay_state;
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

int list_screen_layout_us2(UiListScreen *screen, int unused)
{
    Vec2f picture0_offset, picture2_offset, picture3_offset, picture1_offset;
    Vec2f title, list, prev, next;
    MapOverlay *overlay;
    int index;

    memset(&picture0_offset, 0, 8);
    memset(&picture2_offset, 0, 8);
    memset(&picture3_offset, 0, 8);
    memset(&picture1_offset, 0, 8);
    title = g_list_screen_title_pos;
    list = g_list_screen_list_pos;
    prev = g_list_screen_prev_pos;
    next = g_list_screen_next_pos;
    widget_set_scale(&screen->labels[1], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[2], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[3], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[4], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[5], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[6], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_position(screen->sprites, picture0_offset.x + screen->position[0],
                  picture0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + screen->position[0],
                  picture1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + screen->position[0],
                  picture2_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + screen->position[0],
                  picture3_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, title.x + screen->position[0],
                  title.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], list.x + screen->position[0],
                  list.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], list.x + screen->position[0],
                  list.y + screen->position[1] + 18.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[3], list.x + screen->position[0],
                  list.y + screen->position[1] + 36.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[4], list.x + screen->position[0],
                  list.y + screen->position[1] + 54.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[5], list.x + screen->position[0],
                  list.y + screen->position[1] + 72.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[6], list.x + 8.0f + screen->position[0],
                  list.y + screen->position[1] + 90.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[7], prev.x + screen->position[0],
                  prev.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[8], next.x + screen->position[0],
                  next.y + screen->position[1], 0.0f, 0.0f);
    overlay = &g_map_overlay_state;
    text_format_location_name(screen->text, overlay->level);
    index = g_menu_text_id_table[overlay->level * 2 + 1];
    if (index >= 0)
        label_set_text(&screen->labels[8], (int)GetLocalizedString(index));
    else
        label_set_text(&screen->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}

void list_screen_draw_us2(UiListScreen *object)
{
    UiListScreen *screen = object;

    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    DrawMapOverlay(0, 1);
    map_page_frame_draw(0);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw(screen->labels);
    label_draw(&screen->labels[1]);
    label_draw(&screen->labels[2]);
    label_draw(&screen->labels[3]);
    label_draw(&screen->labels[4]);
    label_draw(&screen->labels[5]);
    label_draw(&screen->labels[6]);
    label_draw(&screen->labels[7]);
    label_draw(&screen->labels[8]);
}
