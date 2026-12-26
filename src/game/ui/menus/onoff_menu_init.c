#include "common.h"
#include "structs/ui.h"

extern void prompt_bar_set_spacing(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts(void *, int, int, int);
extern void prompt_bar_set_text_offsets(void *, float, float, float, float, float, float);
extern int widescreen_screen_update(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));
/* Sets up the on/off option menu: its button prompt bar, labels and position. */
void widescreen_screen_init(UiToggleScreen *menu, UiPool *owner)
{
    int *allocation;
    UiPromptBar *prompt;
    int textA, textB;
    menu->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        menu->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *menu->position = 255.0f;
    (menu->position)[1] = 195.0f;
    prompt = &menu->prompts;
    prompt_bar_init(prompt, owner, g_widescreen_screen_prompt_ids);
    textA = GetLocalizedString(0x31E4);
    textB = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(prompt, textA, textB, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(prompt, 0.65f);
    menu->selected = 0;
    widescreen_screen_update(menu, 0);
}
