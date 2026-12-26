#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));
extern void popup_init_texts_hidden(char *);
extern void popup_init_texts_shown(char *);

/* Starts one of two menu actions, depending on which of two known keys is passed in. (USA v2.00) */
int card_prompts_enter_us2(char *key)
{
    if (g_ui != 0) {
        if (key == (char *)&g_popup_hidden_menu_key)
            popup_init_texts_hidden(&g_ui->popup);
        else if (key == (char *)&g_popup_shown_menu_key)
            popup_init_texts_shown(&g_ui->popup);
    }
    return 0;
}
