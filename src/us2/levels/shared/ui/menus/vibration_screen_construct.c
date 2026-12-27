#include "common.h"
#include "enums/text_id_us2.h"
#include "game/text.h"
#include "game/ui.h"

extern void prompt_bar_set_spacing_us2(void *, float);
extern void prompt_bar_init_us2(void *, void *, void *);
extern void prompt_bar_set_texts_us2(void *, int, int, int);
extern void prompt_bar_set_text_offsets_us2(void *, float, float, float, float, float, float);
extern int controls_screen_update_l00_us2(void *, int);

extern int g_prompt_bar_params_a[2] __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *cell;
} VibrationScreenConstructMenu;

/* Initialises a menu page with a prompt bar of three texts (confirm, back, extra), a sizing cell and the page's first state. */
void vibration_screen_construct_l00_us2(VibrationScreenConstructMenu *menu, void *parent)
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
    prompt_bar_init_us2(prompt_bar, parent, g_prompt_bar_params_a);
    first_text = GetLocalizedString(TEXT_CONTROLS);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_us2(prompt_bar, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_us2(prompt_bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(prompt_bar, 0.4f);
    menu->unk_2D8 = 0;
    controls_screen_update_l00_us2(menu, 0);
}

extern int menu_handle_page_input_e_us2(void *, int);

extern int g_prompt_bar_params_b[2] __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *cell;
} MenuInitPageRecordMenu;

/* Initialises a menu page with a prompt bar of three texts (confirm, back, extra), a sizing cell and the page's first state. */
void menu_init_page_record_h_l00_us2(MenuInitPageRecordMenu *menu, void *parent)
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
    prompt_bar_init_us2(prompt_bar, parent, g_prompt_bar_params_b);
    first_text = GetLocalizedString(TEXT_CONTROLS);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_us2(prompt_bar, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_us2(prompt_bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(prompt_bar, 0.4f);
    menu->unk_2D8 = 0;
    menu_handle_page_input_e_us2(menu, 0);
}

extern int menu_handle_page_input_f_us2(void *, int);

extern int g_prompt_bar_params_c[2] __attribute__((sda));

/* Initialises a menu page with a prompt bar of three texts (confirm, back, extra), a sizing cell and the page's first state. */
void menu_init_page_record_i_l00_us2(MenuInitPageRecordMenu *menu, void *parent)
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
    prompt_bar_init_us2(prompt_bar, parent, g_prompt_bar_params_c);
    first_text = GetLocalizedString(TEXT_CONTROLS);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_us2(prompt_bar, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_us2(prompt_bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(prompt_bar, 0.4f);
    menu->unk_2D8 = 0;
    menu_handle_page_input_f_us2(menu, 0);
}
