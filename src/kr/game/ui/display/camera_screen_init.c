#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern int camera_screen_update_kr(void *menu, int pressed);
extern char *GetLocalizedString (s32);

extern f32 g_camera_screen_prompt_data[2] __attribute__((sda));
extern void prompt_bar_set_text_offsets_kr(u8 *, f32, f32, f32, f32, f32, f32);
extern void prompt_bar_set_spacing_kr(u8 *, f32);

/* Sets up the four option menu: prompt bar, texts and widgets. */
void camera_screen_init_kr(UiToggleScreen *self, UiPool *arg) {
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
    prompt_bar_init_kr(prompt, arg, g_camera_screen_prompt_data);
    textA = GetLocalizedString(TEXT_CAMERA);
    textB = GetLocalizedString(TEXT_TOGGLE);
    textC = GetLocalizedString(TEXT_EXIT);
    prompt_bar_set_texts_kr(prompt, textA, textB, textC);
    prompt_bar_set_text_offsets_kr(prompt, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
    prompt_bar_set_spacing_kr(prompt, 0.65f);
    self->selected = 0;
    camera_screen_update_kr(self, 0);
}

extern void *pool_alloc_cell(void *);
extern void prompt_bar_init_kr(u8 *, void *, f32 *);
extern void prompt_bar_set_texts_kr(u8 *, void *, void *, void *);
