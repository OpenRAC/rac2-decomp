#include "common.h"
#include "structs/ui_pal.h"

extern void *prompt_bar_construct_pal(void *);
extern void *sprite_construct(void *);

/* Shuts the mission screen down: destroys its prompt bar and clears the derived object (PAL version). */
void *popup_construct_pal(UiPopup *object) {
    prompt_bar_construct_pal(&object->prompts);
    sprite_construct(&object->highlight);
    return object;
}

extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts_pal(void *, void *, void *, void *);
extern void prompt_bar_set_spacing_pal(void *, float);

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_pal(UiPopup *self)
{
    void *a;
    void *b;
    void *c;
    UiPromptBar *sub = &self->prompts;

    a = GetLocalizedString(2990);
    b = GetLocalizedString(2989);
    c = GetLocalizedString(2912);

    prompt_bar_set_texts_pal(sub, a, b, c);
    prompt_bar_set_spacing_pal(sub, 0.0f);

    self->unk_2FC = 1;
}

extern int g_menu_prompt_flag_a __attribute__((sda));
extern int g_menu_prompt_flag_b __attribute__((sda));
extern void prompt_bar_set_extras_enabled_pal(int *p, int flag);
extern void prompt_bar_draw_pal(int *p);
extern void sprite_draw(int *p);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
void popup_draw_pal(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_prompt_flag_b != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled_pal(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled_pal(&obj->prompts, 1);
    prompt_bar_draw_pal(&obj->prompts);
    sprite_draw(&obj->highlight);
}
