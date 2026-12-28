#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/ui.h"

extern void prompt_bar_set_spacing_kr(void *, float);
extern void prompt_bar_init_kr(void *, void *, void *);
extern void prompt_bar_set_texts_kr(void *, int, int, int);
extern void prompt_bar_set_text_offsets_kr(void *, float, float, float, float, float, float);
extern int controls_screen_update_l00_kr(void *, int);

extern int g_prompt_bar_params_a[2] __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *cell;
} VibrationScreenConstructMenu;

/* Initialises a menu page with a prompt bar of three texts (confirm, back, extra), a sizing cell and the page's first state. */
void vibration_screen_construct_l00_2_kr(VibrationScreenConstructMenu *menu, void *parent)
{
    int *cell;
    char *prompt_bar;
    int first_text, second_text;
    *(void **)menu = parent;
    if (parent) {
        cell = ui_use_cell(16, pool_alloc_cell(parent));
        menu->cell = cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
    }
    *menu->cell = 255.0f;
    (menu->cell)[1] = 195.0f;
    prompt_bar = (u8 *)menu + 8;
    prompt_bar_init_kr(prompt_bar, parent, g_prompt_bar_params_a);
    first_text = GetLocalizedString(TEXT_CONTROLS);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_kr(prompt_bar, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_kr(prompt_bar, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
    prompt_bar_set_spacing_kr(prompt_bar, 0.4f);
    menu->unk_2D8 = 0;
    controls_screen_update_l00_kr(menu, 0);
}
