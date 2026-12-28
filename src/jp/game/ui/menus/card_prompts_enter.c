#include "common.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"

extern void popup_init_texts_shown_jp(struct UiPopup *popup);

/* The two compared keys live in small data, so this file is built with -G8.
   Their addresses differ from program to program, so they carry no level. */
extern UiState *g_ui;

extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));
extern void popup_init_texts_hidden_jp(char *);

/* Starts one of two menu actions, depending on which of two known keys is passed in. */
int card_prompts_enter_jp(char *key)
{
    if (g_ui != 0) {
        if (key == (char *)&g_popup_hidden_menu_key)
            popup_init_texts_hidden_jp(&g_ui->popup);
        else if (key == (char *)&g_popup_shown_menu_key)
            popup_init_texts_shown_jp(&g_ui->popup);
    }
    return 0;
}
