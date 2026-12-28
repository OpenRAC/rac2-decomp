#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/map_overlay.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern void prompt_bar_set_texts_kr(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b, void *text_c);
extern void prompt_bar_set_spacing_kr(struct UiPromptBar *bar, float spacing);
extern void label_draw_kr(struct UiLabel *label);
extern void *prompt_bar_construct_kr(void *);

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
void mission_screen_draw_parts_kr(UiMissionScreen *screen)
{
    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw_kr(screen->labels);
    label_draw_kr(&screen->labels[1]);
    label_draw_kr(&screen->labels[2]);
}

char *popup_construct_kr(UiPopup *screen)
{
    prompt_bar_construct_kr(&screen->prompts);
    sprite_construct(&screen->highlight);
    return screen;
}

void popup_set_flag_on_kr(UiPopup *popup) {s32 flagValue=1;popup->flag=flagValue;}

void popup_set_row_kr(UiPopup *popup, s32 row) { popup->row = row; }

/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden_kr(UiPopup *popup)
{
    int first = GetLocalizedString(TEXT_SAVE_GAME);
    int second = GetLocalizedString(TEXT_SELECT_FILE);

    prompt_bar_set_texts_kr(&popup->prompts, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_spacing_kr(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_kr(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(TEXT_LOAD_GAME);
    secondText = GetLocalizedString(TEXT_SELECT_FILE);
    thirdText = GetLocalizedString(TEXT_EXIT);

    prompt_bar_set_texts_kr(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing_kr(box, 0.0f);

    popup->unk_2FC = 1;
}

extern int g_menu_prompt_flag_a __attribute__((sda));
extern int g_menu_panel_flag_l00 __attribute__((sda));
extern void prompt_bar_set_extras_enabled_kr(int *p, int flag);
extern void prompt_bar_draw_kr(int *p);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
void popup_draw_kr(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_panel_flag_l00 != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled_kr(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled_kr(&obj->prompts, 1);
    prompt_bar_draw_kr(&obj->prompts);
    sprite_draw(&obj->highlight);
}

extern char *func_L00_0042BAD0_1(char *object);
extern char *func_L00_0042C290_1(char *object);

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
char *list_screen_construct_kr(UiListScreen *object)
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

/* Two views of one object: retail reads .x through $gp and .y through its absolute macro form. */
extern Vec2f D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));

void list_screen_draw_kr(UiListScreen *object)
{
    UiListScreen *screen = object;

    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    DrawMapOverlay_kr(0, 1);
    map_page_frame_draw(0);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw_kr(screen->labels);
    label_draw_kr(&screen->labels[1]);
    label_draw_kr(&screen->labels[2]);
    label_draw_kr(&screen->labels[3]);
    label_draw_kr(&screen->labels[4]);
    label_draw_kr(&screen->labels[5]);
    label_draw_kr(&screen->labels[6]);
    label_draw_kr(&screen->labels[7]);
    label_draw_kr(&screen->labels[8]);
}
