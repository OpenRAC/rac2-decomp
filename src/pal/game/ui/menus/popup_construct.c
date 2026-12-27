#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/moby.h"

extern void *prompt_bar_construct_pal(void *);

/* Shuts the mission screen down: destroys its prompt bar and clears the derived object (PAL version). */
void *popup_construct_pal(UiPopup *screen) {
    prompt_bar_construct_pal(&screen->prompts);
    sprite_construct(&screen->highlight);
    return screen;
}

extern void prompt_bar_set_texts_pal(void *, void *, void *, void *);
extern void prompt_bar_set_spacing_pal(void *, float);

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_pal(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(TEXT_LOAD_GAME);
    secondText = GetLocalizedString(TEXT_SELECT_FILE);
    thirdText = GetLocalizedString(TEXT_EXIT);

    prompt_bar_set_texts_pal(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing_pal(box, 0.0f);

    popup->unk_2FC = 1;
}

extern int g_menu_prompt_flag_a __attribute__((sda));
extern int g_menu_panel_flag_l00 __attribute__((sda));
extern void prompt_bar_set_extras_enabled_pal(int *p, int flag);
extern void prompt_bar_draw_pal(int *p);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
void popup_draw_pal(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_panel_flag_l00 != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled_pal(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled_pal(&obj->prompts, 1);
    prompt_bar_draw_pal(&obj->prompts);
    sprite_draw(&obj->highlight);
}
