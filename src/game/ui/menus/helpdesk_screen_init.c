#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"


/* Resident shared table reached through $gp (small-data symbol). */
extern f32 g_prompt_menu_data[2] __attribute__((sda));


extern int helpdesk_screen_update_l00(u8 *, s32);

/* Sets up a menu with a button prompt bar, its labels and position, then runs its first update. */
void helpdesk_screen_init(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *prompt;
    void *textA, *textB, *textC;
    self->pool = arg;
    if (arg != 0) {
        void *owner = pool_alloc_cell(arg);
        void *allocation = ui_use_cell(16, owner);
        self->position = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = &self->prompts;
    ((f32 *)self->position)[0] = 255.0f;
    ((f32 *)self->position)[1] = 195.0f;
    prompt_bar_init(prompt, arg, g_prompt_menu_data);
    textA = GetLocalizedString(TEXT_HELPDESK);
    textB = GetLocalizedString(TEXT_TOGGLE);
    textC = GetLocalizedString(TEXT_EXIT);
    prompt_bar_set_texts(prompt, textA, textB, textC);
    prompt_bar_set_text_offsets(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(prompt, 0.2f);
    self->selected = 0;
    helpdesk_screen_update_l00(self, 0);
}
